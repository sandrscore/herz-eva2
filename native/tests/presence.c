/* The status in Discord (presence.c), with a stand-in for the app at the other end of the socket. */
#include "../desktop/presence.c"
#include <assert.h>
#include <stdio.h>
#include <sys/stat.h>
#undef main                             /* platform.h gives the program its own */

int settings_japanese;
const char *extras_person(int who) { return who == 1 ? "Shinji" : NULL; }
const char *extras_scenario(int number) { return number == 1 ? "Angel \"Attack\"" : NULL; }
const char *extras_place(int room) { return room == 2 ? "Misato's kitchen" : room == KAWORUS_ROOM ? "Kaworu's room" : NULL; }
const char *extras_angel(int uid) { return uid == 8 ? "Ramiel" : uid == TABRIS ? "Tabris" : NULL; }

static char text[LARGEST + 1];

static int read_message(int from)
{
    Uint32 head[2];
    assert(recv(from, head, 8, MSG_WAITALL) == 8 && head[1] <= LARGEST);
    assert(recv(from, text, head[1], MSG_WAITALL) == (ssize_t)head[1]);
    text[head[1]] = 0;
    return (int)head[0];
}
static void answer(int to, Uint32 kind, const char *what)
{
    const Uint32 head[2] = {kind, (Uint32)strlen(what)};
    /* in two pieces, as it may come */
    assert(send(to, head, 6, 0) == 6);
    SDL_Delay(150);
    assert(send(to, (const char *)head + 6, 2, 0) == 2 && send(to, what, head[1], 0) == (ssize_t)head[1]);
}
static bool quiet(int from, int ms)
{
    char c;
    SDL_Delay(ms);
    return recv(from, &c, 1, MSG_DONTWAIT | MSG_PEEK) < 0;
}
static int answer_call(int door)
{
    const int c = accept(door, NULL, NULL);
    const struct timeval most = {5, 0};
    assert(c >= 0 && !setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &most, sizeof(most)));
    assert(read_message(c) == HELLO && !strcmp(text, "{\"v\":1,\"client_id\":\"" APPLICATION "\"}"));
    return c;
}

static void says(Presence now, const char *first, const char *second)
{
    char top[ROOM], below[ROOM];
    describe(&now, top, below);
    if (strcmp(top, first) || strcmp(below, second))
        printf("%s | %s\n", top, below), assert(!"text");
}

int main(int argc, char **argv)
{
    const char *as = "Playing as Shinji · Angel \"Attack\"";
    says((Presence){AT_TITLE}, "At the title screen", "");
    says((Presence){.at = AT_FREE_ROAM}, "At the title screen", "");           /* nobody is there yet */
    says((Presence){.at = AT_EXTRAS}, "Looking through the Extras", "");
    says((Presence){AT_FREE_ROAM, 1, 1, 2}, as, "Free roam: Misato's kitchen");
    says((Presence){AT_FREE_ROAM, 1, 1, KAWORUS_ROOM}, as, "Free roam: NERV");
    says((Presence){AT_FREE_ROAM, 1, 1, 99}, as, "Free roam");
    says((Presence){AT_SCENE, 1, 1, 2}, as, "Watching a story scene");
    says((Presence){AT_BATTLE, 1, 1, 0, 2, 8}, as, "Unit-01 vs. Ramiel");
    says((Presence){AT_BATTLE, 1, 1, 0, 0, 8}, as, "In battle: Ramiel");
    says((Presence){AT_BATTLE, 1, 1, 0, 2, TABRIS}, as, "In battle with Unit-01");
    says((Presence){AT_BATTLE, 1, 1, 0, 0, TABRIS}, as, "In battle");
    settings_japanese = 1;
    says((Presence){AT_BATTLE, 1, 1, 0, 2, 8}, "Shinji · Angel \"Attack\"", "初号機 対 Ramiel");
    settings_japanese = 0;

    only_folder = "build/native/test-presence-app";
    mkdir(only_folder, 0700);
    struct sockaddr_un at = {.sun_family = AF_UNIX};
    snprintf(at.sun_path, sizeof(at.sun_path), "%s/discord-ipc-1", only_folder);          /* the first number is not always there */
    unlink(at.sun_path);
    retry_after = 300, wait_between = 600;
    const Presence kitchen = {AT_FREE_ROAM, 1, 1, 2}, battle = {AT_BATTLE, 1, 1, 0, 2, 8}, title = {AT_TITLE};
    presence_tell(&title, true);
    assert(!thread && presence_finish());       /* switched off: not even a thread */
    presence_tell(&kitchen, false);
    SDL_Delay(200);                             /* the app is not running yet */
    const int door = socket(AF_UNIX, SOCK_STREAM, 0);
    assert(!bind(door, (struct sockaddr *)&at, sizeof(at)) && !listen(door, 4));
    int app = answer_call(door);
    assert(quiet(app, 300));                    /* waits for READY */
    answer(app, MESSAGE, "{\"cmd\":\"DISPATCH\",\"evt\":\"READY\"}");
    assert(read_message(app) == MESSAGE);
    assert(strstr(text, "\"details\":\"Playing as Shinji · Angel \\\"Attack\\\"\",\"state\":\"Free roam: Misato's kitchen\",\"timestamps\":{\"start\":1"));
    presence_tell(&kitchen, false);
    assert(quiet(app, 300));                    /* nothing new */
    presence_tell(&battle, false), SDL_Delay(120), presence_tell(&title, false);
    assert(read_message(app) == MESSAGE && strstr(text, "\"details\":\"At the title screen\",\"timestamps\""));   /* only the last of them, not too soon */
    answer(app, PING, "{\"x\":1}");
    assert(read_message(app) == PONG && !strcmp(text, "{\"x\":1}"));
    presence_tell(&title, true);                /* off: the connection ends, and the status with it */
    assert(recv(app, text, 1, 0) == 0);
    close(app);
    presence_tell(&title, false);
    app = answer_call(door);
    answer(app, GOODBYE, "{\"code\":4000}");
    assert(recv(app, text, 1, 0) == 0);
    close(app);
    app = answer_call(door);                    /* and once more */
    close(app);
    assert(presence_finish() && !thread);
    unlink(at.sun_path), rmdir(only_folder);
    puts("Presence tests passed");
    return 0;
}
