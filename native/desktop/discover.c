/* Mods from the internet (discover.h). The other thread only has `fresh` while it asks and the chosen offer while it loads,
 * and says it is done by `busy`. */
#include "discover.h"
#include "http.h"
#include "json.h"
#include "mods.h"
#include "sha.h"
#include <stdio.h>
#include <string.h>

#define LIST "https://raw.githubusercontent.com/sandrscore/herz-mods/main/index.json"
#define UNFINISHED ".zip.part"
#define REPLACED ".replaced"                /* beside an archive: it is deleted at the next start, since the running game may use it */
enum { LARGEST_LIST = 8 << 20, OLD_LIST = 10 * 60 * 1000, KEEP_DAYS = 14, TRIES = 5 };
static const Sint64 largest = 64ll << 30;

Offer offers[DISCOVER_MOST];
int offers_count;
static OfferState states[DISCOVER_MOST];    /* only from WAITING on: the others are found out from the mods there are */
static Offer fresh[DISCOVER_MOST];
static int fresh_count;
static const char *server, *mods_folder;
static ListState list_state;
static Uint64 listed_at;
static bool ask;                            /* as soon as nothing else goes on */
static int loading = -1;                    /* the offer, or -1 */
static bool asking, stopped;                /* what the thread does, and that the player does not want it any more */
static SDL_AtomicInt busy, percent, stop, result;

ListState discover_list(void) { return offers_count && list_state != LIST_NOTHING ? LIST_THERE : list_state; }
int discover_percent(void) { return SDL_GetAtomicInt(&percent); }

static void clear(Offer *o)
{
    SDL_free(o->id), SDL_free(o->name), SDL_free(o->version), SDL_free(o->author), SDL_free(o->about);
    for (int i = 0; i < o->parts; i++)
        SDL_free(o->part[i].address);
    *o = (Offer){0};
}

/* It becomes part of a file's name. */
static bool plain(const char *name)
{
    if (!name || *name == '.' || strlen(name) > 64)
        return false;
    for (; *name; name++)
        if (!SDL_isalnum((Uint8)*name) && !strchr("-_.", *name))
            return false;
    return true;
}

static bool usable(const Offer *o)
{
    Sint64 all = 0;
    for (int i = 0; i < o->parts; i++) {
        if (!o->part[i].address || o->part[i].size <= 0 || o->part[i].size > largest || (!server && strncmp(o->part[i].address, "https://", 8)))
            return false;
        all += o->part[i].size;
    }
    return plain(o->id) && plain(o->version) && *o->id && *o->version && o->name && o->format > 0 && o->parts && all == o->size && all <= largest &&
        strlen(o->digest) == 64;
}

/* The parts of an archive: [{"url": "...", "size": 1}] */
static const char *read_parts(const char *p, Offer *o)
{
    char key[16], address[1024];
    for (p = json_space(p + 1); *p != ']';) {
        const int i = SDL_min(o->parts, DISCOVER_PARTS - 1);
        if (*p != '{' || o->parts == DISCOVER_PARTS)
            return NULL;
        o->parts++;
        for (p = json_space(p + 1); *p != '}';) {
            if (!(p = json_text(p, key, sizeof(key))) || *(p = json_space(p)) != ':')
                return NULL;
            p = json_space(p + 1);
            if (*p == '"' && !strcmp(key, "url") && !o->part[i].address && json_text(p, address, sizeof(address)))
                o->part[i].address = SDL_strdup(address);
            else if (!strcmp(key, "size"))
                o->part[i].size = SDL_strtoll(p, NULL, 10);
            if (!(p = json_value(p)))
                return NULL;
            p = json_space(p);
            p = *p == ',' ? json_space(p + 1) : p;
        }
        p = json_space(p + 1);
        p = *p == ',' ? json_space(p + 1) : p;
    }
    return p + 1;
}

static const char *read_offer(const char *p, Offer *o)
{
    const struct { const char *key; char **to; } texts[] = {
        {"id", &o->id}, {"name", &o->name}, {"version", &o->version}, {"author", &o->author}, {"description", &o->about}};
    char key[32], out[1000];
    if (*p != '{')
        return NULL;
    for (p = json_space(p + 1); *p != '}';) {
        if (!(p = json_text(p, key, sizeof(key))) || *(p = json_space(p)) != ':')
            return NULL;
        p = json_space(p + 1);
        if (*p == '[' && !strcmp(key, "files") && !o->parts) {
            p = read_parts(p, o);
        } else {
            if (*p == '"' && json_text(p, out, sizeof(out))) {
                for (unsigned i = 0; i < SDL_arraysize(texts); i++)
                    if (!strcmp(texts[i].key, key) && *out)
                        SDL_free(*texts[i].to), *texts[i].to = SDL_strdup(out);
                if (!strcmp(key, "sha256"))
                    SDL_strlcpy(o->digest, out, sizeof(o->digest));
            } else if (!strcmp(key, "format")) {
                o->format = SDL_atoi(p);
            } else if (!strcmp(key, "size")) {
                o->size = SDL_strtoll(p, NULL, 10);
            }
            p = json_value(p);
        }
        if (!p)
            return NULL;
        p = json_space(p);
        p = *p == ',' ? json_space(p + 1) : p;
    }
    return p + 1;
}

/* {"format": 1, "mods": [...]}. What makes no sense or is there twice is left out. False if it is no such list at all */
static bool read_list(const char *p)
{
    char key[32];
    bool found = false;
    while (fresh_count)
        clear(&fresh[--fresh_count]);
    p = json_space(p);
    if (*p != '{')
        return false;
    for (p = json_space(p + 1); *p != '}';) {
        if (!(p = json_text(p, key, sizeof(key))) || *(p = json_space(p)) != ':')
            return false;
        p = json_space(p + 1);
        if (*p == '[' && !strcmp(key, "mods") && !found) {
            found = true;
            for (p = json_space(p + 1); *p != ']';) {
                Offer o = {0};
                p = read_offer(p, &o);
                bool good = p && usable(&o) && fresh_count < DISCOVER_MOST;
                for (int i = 0; good && i < fresh_count; i++)
                    good = strcmp(fresh[i].id, o.id) != 0;
                if (good)
                    fresh[fresh_count++] = o;
                else
                    clear(&o);
                if (!p)
                    return false;
                p = json_space(p);
                p = *p == ',' ? json_space(p + 1) : p;
            }
            p++;
        } else if (!(p = json_value(p))) {
            return false;
        }
        p = json_space(p);
        p = *p == ',' ? json_space(p + 1) : p;
    }
    return found;
}

typedef struct { char *data; size_t size; } Answer;

static bool take_list(void *data, const void *bytes, size_t size)
{
    Answer *a = data;
    if (SDL_GetAtomicInt(&stop) || a->size + size > LARGEST_LIST)
        return false;
    memcpy(a->data + a->size, bytes ? bytes : "", size);
    a->size += size, a->data[a->size] = 0;
    return true;
}

static bool get_list(void)
{
    Answer a = {SDL_calloc(1, LARGEST_LIST + 1), 0};
    const bool good = a.data && http_get(server ? server : LIST, 0, take_list, &a) == 200 && read_list(a.data);
    SDL_free(a.data);
    return good;
}

typedef struct { SDL_IOStream *out; Sha sha; Sint64 done, end, size; bool full; } Load;

static bool take_file(void *data, const void *bytes, size_t size)
{
    Load *l = data;
    if (SDL_GetAtomicInt(&stop) || l->done + (Sint64)size > l->end)
        return false;
    if (size && SDL_WriteIO(l->out, bytes, size) != size) {
        l->full = true;
        return false;
    }
    if (size)
        sha_add(&l->sha, bytes, size);
    l->done += size;
    SDL_SetAtomicInt(&percent, (int)(l->done * 100 / l->size));
    return true;
}

/* Adds up what is there from before. False if it can't be used */
static bool take_before(Load *l, const char *path)
{
    static Uint8 piece[1 << 16];
    SDL_IOStream *f = SDL_IOFromFile(path, "rb");
    const Sint64 there = f ? SDL_GetIOSize(f) : 0;
    bool good = there <= l->size;
    while (good && l->done < there && !SDL_GetAtomicInt(&stop)) {
        const size_t n = SDL_ReadIO(f, piece, sizeof(piece));
        good = n > 0;
        sha_add(&l->sha, piece, n), l->done += n;
        SDL_SetAtomicInt(&percent, (int)(l->done * 100 / l->size));
    }
    SDL_CloseIO(f);
    return good;
}

/* Into an unfinished file first, which stays there if something goes wrong. The archive is only there if it is complete and right. */
static OfferState load(const Offer *o)
{
    Load l = {.size = o->size};
    char *path = NULL, *part = NULL, digest[65];
    OfferState now = OFFER_NEW;
    SDL_asprintf(&path, "%s%s-%s.zip", mods_folder, o->id, o->version), SDL_asprintf(&part, "%s.part", path);
    SDL_CreateDirectory(mods_folder);
    sha_begin(&l.sha);
    if (!take_before(&l, part))
        SDL_RemovePath(part), sha_begin(&l.sha), l.done = 0;
    l.out = SDL_IOFromFile(part, "ab");
    if (!l.out)
        now = OFFER_NO_ROOM;
    Sint64 start = 0;
    bool anew = false;
    for (int i = 0, tries = 0; i < o->parts && now == OFFER_NEW && !SDL_GetAtomicInt(&stop);) {
        const Sint64 before = l.done;
        l.end = start + o->part[i].size;
        const int status = l.done < l.end ? http_get(o->part[i].address, l.done - start, take_file, &l) : 200;
        if (l.done == l.end) {
            start = l.end, i++, tries = 0;
            continue;
        }
        if (SDL_GetAtomicInt(&stop))
            break;
        tries = l.done > before ? 1 : tries + 1;        /* the connection may come back */
        anew = status == 416 || (status == 200 && before > start);  /* it cannot go on from there, so the next time it starts anew */
        if (l.full)
            now = OFFER_NO_ROOM;
        else if (tries == TRIES || status)              /* a complete answer, but not this */
            now = OFFER_NO_ANSWER;
        for (int wait = 0; now == OFFER_NEW && wait < tries * 10 && !SDL_GetAtomicInt(&stop); wait++)
            SDL_Delay(100);
    }
    if (l.out && !SDL_CloseIO(l.out) && now == OFFER_NEW)
        now = OFFER_NO_ROOM;
    if (anew)
        SDL_RemovePath(part);
    if (now == OFFER_NEW && l.done == l.size) {
        sha_end(&l.sha, digest);
        if (SDL_strcasecmp(digest, o->digest))
            now = OFFER_WRONG, SDL_RemovePath(part);
        else
            now = SDL_RenamePath(part, path) ? OFFER_INSTALLED : OFFER_NO_ROOM;
    }
    if (now != OFFER_INSTALLED && now != OFFER_NEW)
        fprintf(stderr, "Mod %s could not be downloaded (%d)\n", o->id, now);
    SDL_free(path), SDL_free(part);
    return now;
}

static int SDLCALL work(void *data)
{
    SDL_SetAtomicInt(&result, data ? (int)load(data) : get_list());
    SDL_SetAtomicInt(&busy, 0);
    return 0;
}

static bool begin(Offer *o)
{
    SDL_SetAtomicInt(&busy, 1), SDL_SetAtomicInt(&stop, 0), SDL_SetAtomicInt(&percent, 0);
    SDL_Thread *thread = SDL_CreateThread(work, "mods", o);
    if (!thread)
        SDL_SetAtomicInt(&busy, 0);
    SDL_DetachThread(thread);
    return thread;
}

void discover_start(const char *test_server, const char *folder)
{
    int count = 0;
    SDL_Time now = 0;
    server = test_server, mods_folder = folder;
    char **names = folder ? SDL_GlobDirectory(folder, "*", 0, &count) : NULL;
    SDL_GetCurrentTime(&now);
    for (int i = 0; i < count; i++) {
        char *path = NULL;
        SDL_PathInfo info;
        const size_t n = strlen(names[i]), a = strlen(UNFINISHED), b = strlen(REPLACED);
        SDL_asprintf(&path, "%s%s", folder, names[i]);
        const size_t all = strlen(path);
        if (n > a && !strcmp(names[i] + n - a, UNFINISHED) && SDL_GetPathInfo(path, &info) &&
            now - info.modify_time > KEEP_DAYS * 86400ll * SDL_NS_PER_SECOND) {
            SDL_RemovePath(path);
        } else if (n > b && !strcmp(names[i] + n - b, REPLACED)) {
            path[all - b] = 0;
            const bool gone = SDL_RemovePath(path);
            path[all - b] = *REPLACED;
            if (gone)
                SDL_RemovePath(path);
        }
        SDL_free(path);
    }
    SDL_free(names);
}

void discover_look(void)
{
    ask |= !(asking && SDL_GetAtomicInt(&busy)) && (list_state != LIST_THERE || SDL_GetTicks() - listed_at > OLD_LIST);
    if (ask && !offers_count)
        list_state = LIST_ASKING;
}

static const Mod *installed(const char *id)
{
    for (int i = 0; i < mods_count; i++)
        if (!strcmp(mods[i]->id, id))
            return mods[i];
    return NULL;
}

OfferState discover_offer(int i)
{
    if (states[i] >= OFFER_WAITING)
        return states[i];
    const Mod *m = installed(offers[i].id);
    const bool there = m && m->problem != MOD_DAMAGED && m->problem != MOD_NO_INFO;
    if (there && !mods_newer(offers[i].version, m->version))
        return OFFER_INSTALLED;
    return offers[i].format > MODS_FORMAT ? OFFER_TOO_NEW : there ? OFFER_UPDATE : OFFER_NEW;
}

bool discover_choose(int i)
{
    const OfferState now = discover_offer(i);
    if (now == OFFER_LOADING)
        stopped = true, SDL_SetAtomicInt(&stop, 1);
    else if (now == OFFER_WAITING)
        states[i] = OFFER_NEW;
    else if (now == OFFER_INSTALLED || now == OFFER_TOO_NEW || !mods_folder)
        return false;
    else
        states[i] = OFFER_WAITING;
    return true;
}

/* The archive in the same folder that this one came for is not needed any more. */
static void mark_replaced(const Offer *o)
{
    const size_t n = strlen(mods_folder);
    const Mod *m = installed(o->id);
    if (!m || !m->archive || strncmp(m->path, mods_folder, n))
        return;
    const char *name = m->path + n;             /* mods.c puts another slash between them */
    char *own = NULL, *mark = NULL;
    while (*name == '/')
        name++;
    SDL_asprintf(&own, "%s-%s.zip", o->id, o->version), SDL_asprintf(&mark, "%s%s" REPLACED, mods_folder, name);
    if (!strpbrk(name, "/\\") && strcmp(name, own))
        SDL_SaveFile(mark, "", 0);
    SDL_free(own), SDL_free(mark);
}

bool discover_poll(void)
{
    bool come = false;
    if (SDL_GetAtomicInt(&busy))
        return false;
    if (asking) {
        asking = false;
        if (SDL_GetAtomicInt(&result)) {
            while (offers_count)
                clear(&offers[--offers_count]);
            memcpy(offers, fresh, sizeof(offers)), offers_count = fresh_count;
            memset(fresh, 0, sizeof(fresh)), fresh_count = 0;
            memset(states, 0, sizeof(states));
            list_state = LIST_THERE, listed_at = SDL_GetTicks();
        } else {
            list_state = LIST_FAILED;
        }
    }
    if (loading >= 0) {
        const OfferState now = (OfferState)SDL_GetAtomicInt(&result);
        come = now == OFFER_INSTALLED;
        if (come)
            mark_replaced(&offers[loading]);
        states[loading] = come || stopped ? OFFER_NEW : now;
        loading = -1;
    }
    for (int i = 0; i < offers_count && loading < 0; i++)
        if (states[i] == OFFER_WAITING) {
            states[i] = OFFER_LOADING, stopped = false;
            if (begin(&offers[i]))
                loading = i;
            else
                states[i] = OFFER_NO_ANSWER;
        }
    if (ask && loading < 0) {
        ask = false, asking = begin(NULL);
        if (!asking)
            list_state = LIST_FAILED;
    }
    return come;
}

bool discover_finish(void)
{
    SDL_SetAtomicInt(&stop, 1);
    for (int i = 0; i < 200 && SDL_GetAtomicInt(&busy); i++)
        SDL_Delay(10);
    return !SDL_GetAtomicInt(&busy);
}
