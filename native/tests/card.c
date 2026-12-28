/* Saves from before the scenarios had folders are sorted into them once, and kept in "backup". */
#include "card.h"
#include "platform.h"
#include "desktop_saves.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(e) ((e) ? (void)0 : (SDL_Log("%s:%d: %s", __FILE__, __LINE__, #e), exit(1)))

extern CROSS int sceMcOpen(int port, int slot, const char *name, int mode);
extern CROSS int sceMcSync(int mode, int *which, int *result);
extern CROSS int sceMcRead(int fd, void *out, int size);
extern CROSS int sceMcClose(int fd);

enum { GAME = 0x66EE8, SCENARIO_AT = 0x58726, REST = 0xACED8 - GAME };
static char root[512];
static SaveFile files[SAVE_FILES];
static unsigned char data[REST > GAME ? REST : GAME];

static const char *at(const char *name)
{
    static char path[4][1024];
    static int next;
    char *p = path[next++ & 3];
    SDL_snprintf(p, sizeof(path[0]), "%s/%s", root, name);
    return p;
}

/* A save made by the game, told apart by its day. */
static void put(int number, int scenario, int day, int size)
{
    char name[128];
    SaveInfo info = {.magic = 0x20030729, .day = day, .size = GAME};
    memset(data, 0, sizeof(data));
    SDL_snprintf(name, sizeof(name), "BISLPS-25299-%02d", number);
    CHECK(SDL_CreateDirectory(at(name)));
    SDL_snprintf(name, sizeof(name), "BISLPS-25299-%02d/icon.sys", number);
    CHECK(SDL_SaveFile(at(name), data, REST));
    memcpy(data, &info, sizeof(info));
    data[SCENARIO_AT] = scenario;
    SDL_snprintf(name, sizeof(name), "BISLPS-25299-%02d/BISLPS-25299-%02d", number, number);
    CHECK(SDL_SaveFile(at(name), data, size));
}

static void clear(const char *path)
{
    int count = 0;
    char **names = SDL_GlobDirectory(path, NULL, 0, &count), one[1024];
    for (int pass = 0; pass < 4; pass++)            /* folders go once they are empty */
        for (int i = 0; i < count; i++) {
            SDL_snprintf(one, sizeof(one), "%s/%s", path, names[i]);
            SDL_RemovePath(one);
        }
    SDL_free(names);
    SDL_RemovePath(path);
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    SDL_strlcpy(root, argv[1], sizeof(root));
    clear(root);

    CHECK(!card_open(root));                        /* a new player */
    CHECK(desktop_saves(1, files) == 0 && !SDL_GetPathInfo(at("backup"), NULL));

    put(1, 1, 11, GAME);
    put(3, 2, 13, GAME);
    put(4, 1, 14, GAME);
    put(7, 1, 17, 1000);                            /* cut off */
    put(9, 27, 19, GAME);
    put(11, 1, 21, GAME);
    CHECK(!card_open(root));
    CHECK(desktop_saves(1, files) == 3);
    CHECK(files[0].state == SAVE_GOOD && files[0].info.day == 11 && files[1].info.day == 14);
    CHECK(files[2].state == SAVE_BROKEN && files[3].info.day == 21 && files[4].state == SAVE_NONE);
    CHECK(desktop_saves(2, files) == 1 && files[0].info.day == 13);
    CHECK(desktop_saves(27, files) == 1 && files[0].info.day == 19 && files[0].time);
    CHECK(SDL_GetPathInfo(at("backup/BISLPS-25299-11/BISLPS-25299-11"), NULL));
    CHECK(!SDL_GetPathInfo(at("BISLPS-25299-11"), NULL) && !SDL_GetPathInfo(at("backup.part"), NULL));
    SDL_PathInfo a, b;
    CHECK(SDL_GetPathInfo(at("backup/BISLPS-25299-04/BISLPS-25299-04"), &a));
    CHECK(SDL_GetPathInfo(at("scenario 01/BISLPS-25299-02/BISLPS-25299-02"), &b));
    CHECK(a.size == b.size && SDL_NS_TO_SECONDS(a.modify_time) == SDL_NS_TO_SECONDS(b.modify_time));

    /* The next start changes nothing. A save the player puts there goes to the end of its list. */
    put(1, 2, 31, GAME);
    /* An earlier start was stopped after it had changed only the file's name. */
    CHECK(SDL_RenamePath(at("BISLPS-25299-01/BISLPS-25299-01"), at("BISLPS-25299-01/BISLPS-25299-02")));
    CHECK(!card_open(root));
    CHECK(desktop_saves(1, files) == 3 && desktop_saves(2, files) == 2 && files[1].info.day == 31);

    /* The game reads the chosen scenario's files. */
    static SaveInfo info;
    int fd, which;
    desktop_save_folder(2);
    sceMcOpen(0, 0, "/BISLPS-25299-02/BISLPS-25299-02", 1);
    sceMcSync(0, &which, &fd);
    CHECK(fd >= 0);
    sceMcRead(fd, &info, sizeof(info));
    sceMcClose(fd);
    CHECK(info.day == 31);

    clear(root);
    SDL_Log("saves: ok");
    return 0;
}
