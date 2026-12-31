/* The player's status in Discord (presence.h). The app listens on a pipe or a socket of this PC. Each message is a kind and a length, both
 * 4 bytes, and JSON. A thread of its own talks to it, as the app may be slow, closed or started later. */
#include "presence.h"
#include "extras.h"
#include "pages.h"
#include <SDL3/SDL.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#endif

#define APPLICATION "1588059321013379134"       /* HERZ, as registered with Discord. This number is public */
#define PICTURE "https://raw.githubusercontent.com/sandrscore/herz-eva2/master/native/desktop/icon/herz.png"
enum { HELLO, MESSAGE, GOODBYE, PING, PONG };   /* the kinds */
enum { BARDIEL = 11, MASS_PRODUCTION = 15, TABRIS = 29, KAWORUS_ROOM = 16, CENTRAL_DOGMA = 18 };
enum { ROOM = 128, LARGEST = 1 << 16, PIPES = 10 };

static int retry_after = 15000, wait_between = 4000;    /* ms. Discord takes five changes in 20 s */

static SDL_Thread *thread;
static SDL_Mutex *lock;
static SDL_AtomicInt stop, ended;
static struct { char top[ROOM], below[ROOM]; bool off; } wanted;       /* under the lock */
static Sint64 since;                            /* ms since 1970: HERZ started */

/* ---- What it says: nothing that gives the story away ---- */

static void describe(const Presence *now, char *top, char *below)
{
    static const Text evas[] = {{"Unit-00", "零号機"}, {"Unit-01", "初号機"}, {"Unit-02", "弐号機"}, {"Unit-03", "参号機"}, {"Unit-04", "四号機"}};
    static const Text title = {"At the title screen", "タイトル画面"}, extras = {"Looking through the Extras", "エクストラを閲覧中"}, as = {"Playing as %s · %s", "%s · %s"},
        scene = {"Watching a story scene", "イベント中"}, minigame = {"Playing a minigame", "ミニゲーム中"}, roam = {"Free roam", "フリーモード"},
        roam_at = {"Free roam: %s", "フリーモード：%s"}, nerv = {"NERV", "ネルフ"}, battle = {"In battle", "戦闘中"}, piloting = {"In battle with %s", "%sで戦闘中"},
        against = {"In battle: %s", "戦闘中：%s"}, both = {"%s vs. %s", "%s 対 %s"};
    const char *who = extras_person(now->player), *scenario = extras_scenario(now->scenario);
    *top = *below = 0;
    if (now->at == AT_TITLE || now->at == AT_EXTRAS || !who || !scenario) {
        SDL_strlcpy(top, now->at == AT_EXTRAS ? SAY(extras) : SAY(title), ROOM);
        return;
    }
    SDL_snprintf(top, ROOM, SAY(as), who, scenario);
    if (now->at == AT_SCENE || now->at == AT_MINIGAME) {
        SDL_strlcpy(below, now->at == AT_SCENE ? SAY(scene) : SAY(minigame), ROOM);
    } else if (now->at == AT_FREE_ROAM) {
        const char *place = now->place == KAWORUS_ROOM || now->place == CENTRAL_DOGMA ? SAY(nerv) : extras_place(now->place);
        SDL_snprintf(below, ROOM, place ? SAY(roam_at) : SAY(roam), place);
    } else {
        const char *eva = now->eva >= 1 && now->eva <= CHEAT_EVAS ? SAY(evas[now->eva - 1]) : NULL;
        const char *angel = now->angel == BARDIEL || now->angel == MASS_PRODUCTION || now->angel == TABRIS ? NULL : extras_angel(now->angel);
        if (eva && angel)
            SDL_snprintf(below, ROOM, SAY(both), eva, angel);
        else
            SDL_snprintf(below, ROOM, eva ? SAY(piloting) : angel ? SAY(against) : SAY(battle), eva ? eva : angel);
    }
}

/* ---- The connection ---- */

#ifdef _WIN32
static HANDLE line = INVALID_HANDLE_VALUE;
static bool connected(void) { return line != INVALID_HANDLE_VALUE; }
static void hang_up(void)
{
    if (connected())
        CloseHandle(line);
    line = INVALID_HANDLE_VALUE;
}
static bool dial(void)
{
    char name[40];
    for (int i = 0; i < PIPES && !connected(); i++) {
        SDL_snprintf(name, sizeof(name), "\\\\.\\pipe\\discord-ipc-%d", i);
        line = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, NULL);
    }
    return connected();
}
static bool put(const void *data, int size)
{
    DWORD done;
    return WriteFile(line, data, size, &done, NULL) && (int)done == size;
}
/* What is there already, or -1 if the other side is gone */
static int get(void *data, int size)
{
    DWORD there, done;
    if (!PeekNamedPipe(line, NULL, 0, NULL, &there, NULL))
        return -1;
    if (!there)
        return 0;
    return ReadFile(line, data, SDL_min((DWORD)size, there), &done, NULL) ? (int)done : -1;
}
static int process(void) { return (int)GetCurrentProcessId(); }
#else
static int line = -1;
static const char *only_folder;                 /* a test's */
static bool connected(void) { return line >= 0; }
static void hang_up(void)
{
    if (connected())
        close(line);
    line = -1;
}
static bool dial_at(const char *folder, const char *inside)
{
    struct sockaddr_un at = {.sun_family = AF_UNIX};
    for (int i = 0; folder && *folder && i < PIPES; i++) {
        if (SDL_snprintf(at.sun_path, sizeof(at.sun_path), "%s/%sdiscord-ipc-%d", folder, inside, i) >= (int)sizeof(at.sun_path))
            return false;
        if ((line = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0)) < 0)
            return false;
        if (!connect(line, (struct sockaddr *)&at, sizeof(at)))
            return true;
        hang_up();
    }
    return false;
}
/* The app itself, and as a Flatpak or a Snap */
static bool dial(void)
{
    static const char *const inside[] = {"", "app/com.discordapp.Discord/", ".flatpak/com.discordapp.Discord/xdg-run/", "snap.discord/"};
    if (only_folder)
        return dial_at(only_folder, "");
    for (unsigned i = 0; i < SDL_arraysize(inside); i++)
        if (dial_at(SDL_getenv("XDG_RUNTIME_DIR"), inside[i]))
            return true;
    return dial_at(SDL_getenv("TMPDIR"), "") || dial_at("/tmp", "");
}
static bool put(const void *data, int size) { return send(line, data, size, MSG_NOSIGNAL | MSG_DONTWAIT) == size; }
static int get(void *data, int size)
{
    const ssize_t n = recv(line, data, size, MSG_DONTWAIT);
    return n > 0 ? (int)n : n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) ? 0 : -1;
}
static int process(void) { return (int)getpid(); }
#endif

static struct { Uint8 data[8 + LARGEST]; int size; } in;        /* what has come so far */
static bool ready;                              /* Discord has answered to HELLO */

static bool send_message(Uint32 kind, const void *text, int size)
{
    static Uint8 out[8 + LARGEST];              /* in one piece: the app reads kind and length together */
    const Uint32 head[2] = {SDL_Swap32LE(kind), SDL_Swap32LE((Uint32)size)};
    memcpy(out, head, 8), memcpy(out + 8, text, size);
    return put(out, 8 + size);
}

/* Reads what has come. False: the connection is of no more use. */
static bool listen_to_it(void)
{
    for (;;) {
        const int n = get(in.data + in.size, sizeof(in.data) - in.size);
        if (n <= 0)
            return !n;
        in.size += n;
        for (;;) {
            Uint32 head[2];
            if (in.size < 8)
                break;
            memcpy(head, in.data, 8);
            const Uint32 kind = SDL_Swap32LE(head[0]), size = SDL_Swap32LE(head[1]);
            if (size > LARGEST || kind == GOODBYE)
                return false;
            if (in.size < 8 + (int)size)
                break;
            if (kind == PING && !send_message(PONG, in.data + 8, (int)size))
                return false;
            ready |= kind == MESSAGE;           /* the first is READY. The rest repeat what was sent */
            in.size -= 8 + (int)size;
            memmove(in.data, in.data + 8 + size, in.size);
        }
    }
}

static void quote(char *out, size_t room, const char *text)
{
    size_t n = 0;
    for (; *text && n + 2 < room; text++) {
        if (*text == '"' || *text == '\\')
            out[n++] = '\\';
        out[n++] = *text;
    }
    out[n] = 0;
}

static bool send_status(const char *top, const char *below)
{
    static int number;
    char text[2048], a[2 * ROOM + 2], b[2 * ROOM + 2], second[2 * ROOM + 20] = "";
    quote(a, sizeof(a), top), quote(b, sizeof(b), below);
    if (*b)
        SDL_snprintf(second, sizeof(second), "\"state\":\"%s\",", b);
    const int size = SDL_snprintf(text, sizeof(text),
        "{\"cmd\":\"SET_ACTIVITY\",\"nonce\":\"%d\",\"args\":{\"pid\":%d,\"activity\":{\"details\":\"%s\",%s\"timestamps\":{\"start\":%" SDL_PRIs64 "},"
        "\"assets\":{\"large_image\":\"" PICTURE "\",\"large_text\":\"Shin Seiki Evangelion 2\"}}}}", ++number, process(), a, second, since);
    return size < (int)sizeof(text) && send_message(MESSAGE, text, size);
}

static int talk(void *unused)
{
    static const char hello[] = "{\"v\":1,\"client_id\":\"" APPLICATION "\"}";
    char top[ROOM], below[ROOM], sent_top[ROOM] = "", sent_below[ROOM] = "";
    Uint64 next_try = 0, next_word = 0;
    while (!SDL_GetAtomicInt(&stop)) {
        SDL_LockMutex(lock);
        const bool off = wanted.off;
        memcpy(top, wanted.top, ROOM), memcpy(below, wanted.below, ROOM);
        SDL_UnlockMutex(lock);
        const Uint64 now = SDL_GetTicks();
        if (off && connected())
            hang_up();                          /* the status goes with it */
        if (!off && !connected() && now >= next_try) {
            next_try = now + retry_after;
            ready = false, in.size = 0, *sent_top = 0;
            if (dial() && !send_message(HELLO, hello, sizeof(hello) - 1))
                hang_up();
        }
        if (connected() && !listen_to_it())
            hang_up();
        if (connected() && ready && now >= next_word && (strcmp(top, sent_top) || strcmp(below, sent_below))) {
            next_word = now + wait_between;
            memcpy(sent_top, top, ROOM), memcpy(sent_below, below, ROOM);
            if (!send_status(top, below))
                hang_up();
        }
        SDL_Delay(100);
    }
    hang_up();
    SDL_SetAtomicInt(&ended, 1);
    return 0;
}

/* ---- For the main thread ---- */

void presence_tell(const Presence *now, bool off)
{
    char top[ROOM] = "", below[ROOM] = "";
    if (!lock) {
        SDL_Time time;
        if (off || !(lock = SDL_CreateMutex()))
            return;
        since = SDL_GetCurrentTime(&time) ? time / 1000000 - (Sint64)SDL_GetTicks() : 0;
        wanted.off = true;
        thread = SDL_CreateThread(talk, "discord", NULL);
    }
    if (!off)
        describe(now, top, below);
    SDL_LockMutex(lock);
    wanted.off = off;
    memcpy(wanted.top, top, ROOM), memcpy(wanted.below, below, ROOM);
    SDL_UnlockMutex(lock);
}

bool presence_finish(void)
{
    if (!thread)
        return true;
    SDL_SetAtomicInt(&stop, 1);
    for (int i = 0; i < 100 && !SDL_GetAtomicInt(&ended); i++)
        SDL_Delay(5);
    if (!SDL_GetAtomicInt(&ended))
        return false;
    SDL_WaitThread(thread, NULL), thread = NULL;
    return true;
}
