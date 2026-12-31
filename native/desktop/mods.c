/* The player's mods (mods.h): finds them, reads their archives and keeps their order. */
#include "mods.h"
#include "inflate.h"
#include <stdio.h>
#include <string.h>

enum { FORMAT = 2, LARGEST_INFO = 1 << 20, LARGEST_INFLATED = 1 << 30, FOLDERS = 4 };

Mod *mods[MODS_MOST];
int mods_count;
static char *folders[FOLDERS];
static char *added[MODS_MOST];          /* mods_add */
static int folder_count, added_count;
/* What the file says. It may have mods that are not there now, which keep their place. */
static struct { char *id; bool on; } *wanted;
static int wanted_count;

static Uint32 u16(const Uint8 *p) { return p[0] | p[1] << 8; }
static Uint32 u32(const Uint8 *p) { return u16(p) | u16(p + 2) << 16; }
static Uint64 u64(const Uint8 *p) { return u32(p) | (Uint64)u32(p + 4) << 32; }

static bool read_at(SDL_IOStream *f, Uint64 at, void *out, size_t size)
{
    return SDL_SeekIO(f, (Sint64)at, SDL_IO_SEEK_SET) == (Sint64)at && SDL_ReadIO(f, out, size) == size;
}

static void add_file(Mod *m, ModFile file)
{
    if (m->file_count % 64 == 0)
        m->files = SDL_realloc(m->files, (m->file_count + 64) * sizeof(*m->files));
    m->files[m->file_count++] = file;
}

/* A .zip's list of files is at its end. Large archives have a second, 64-bit form of each number. */
bool mod_list_archive(Mod *m)
{
    enum { END = 22, END64 = 56, FAR = 20, ENTRY = 46, COMMENT = 0xFFFF, LIST = 64 << 20 };
    SDL_IOStream *f = SDL_IOFromFile(m->path, "rb");
    const Sint64 all = f ? SDL_GetIOSize(f) : 0;
    const size_t tail = SDL_min(all, END + COMMENT + FAR);
    Uint8 *end = SDL_malloc(tail + 1), *list = NULL, far[END64];
    bool good = false;
    Sint64 at = (Sint64)tail - END;
    if (all < END || !read_at(f, all - tail, end, tail))
        goto done;
    while (at >= 0 && (u32(end + at) != 0x06054B50 || at + END + u16(end + at + 20) > (Sint64)tail))
        at--;
    if (at < 0)
        goto done;
    Uint64 count = u16(end + at + 10), size = u32(end + at + 12), from = u32(end + at + 16);
    if (at >= FAR && u32(end + at - FAR) == 0x07064B50) {
        if (!read_at(f, u64(end + at - FAR + 8), far, END64) || u32(far) != 0x06064B50)
            goto done;
        count = u64(far + 32), size = u64(far + 40), from = u64(far + 48);
    }
    if (size > LIST || from > (Uint64)all || size > all - from || !(list = SDL_malloc(size + 1)) || !read_at(f, from, list, size))
        goto done;
    for (Uint8 *p = list, *stop = list + size; count; count--) {
        if (stop - p < ENTRY || u32(p) != 0x02014B50)
            goto done;
        const Uint32 flags = u16(p + 8), method = u16(p + 10), name = u16(p + 28), more = u16(p + 30);
        if ((size_t)(stop - p) < (size_t)ENTRY + name + more + u16(p + 32))
            goto done;
        ModFile file = {.at = u32(p + 42), .packed = u32(p + 20), .size = u32(p + 24), .checksum = u32(p + 16), .deflated = method == 8};
        for (const Uint8 *x = p + ENTRY + name, *last = x + more; last - x >= 4; x += 4 + u16(x + 2)) {
            const Uint8 *n = x + 4, *n_end = n + u16(x + 2);
            if (n_end > last)
                goto done;
            Uint64 *const large[] = {&file.size, &file.packed, &file.at};
            for (int i = 0; u16(x) == 1 && i < 3; i++)
                if (*large[i] == 0xFFFFFFFF) {
                    if (n_end - n < 8)
                        goto done;
                    *large[i] = u64(n), n += 8;
                }
        }
        const char *text = (const char *)p + ENTRY;
        if (name && text[name - 1] != '/') {
            if (flags & 1 || (method && method != 8) || (!method && file.packed != file.size) ||
                file.at > (Uint64)all || file.packed > all - file.at || (file.deflated && file.size > LARGEST_INFLATED)) {
                fprintf(stderr, "Mod %s: %.*s cannot be read\n", m->path, (int)name, text);
                goto done;
            }
            file.name = SDL_strndup(text, name);
            for (char *c = file.name; *c; c++)
                *c = *c == '\\' ? '/' : *c;
            add_file(m, file);
        }
        p += ENTRY + name + more + u16(p + 32);
    }
    good = true;
done:
    SDL_CloseIO(f);
    SDL_free(end), SDL_free(list);
    return good;
}

static bool list_folder(Mod *m)
{
    int count = 0;
    char **names = SDL_GlobDirectory(m->path, NULL, 0, &count);
    for (int i = 0; i < count; i++) {
        char *full = NULL;
        SDL_PathInfo info;
        SDL_asprintf(&full, "%s/%s", m->path, names[i]);
        if (SDL_GetPathInfo(full, &info) && info.type == SDL_PATHTYPE_FILE) {
            ModFile file = {.name = SDL_strdup(names[i]), .at = info.modify_time, .packed = info.size, .size = info.size};
            for (char *c = file.name; *c; c++)
                *c = *c == '\\' ? '/' : *c;
            add_file(m, file);
        }
        SDL_free(full);
    }
    SDL_free(names);
    return names != NULL;
}

static int by_name(const void *a, const void *b) { return SDL_strcasecmp(((const ModFile *)a)->name, ((const ModFile *)b)->name); }

const ModFile *mod_file(const Mod *m, const char *name)
{
    char full[512];
    if (SDL_snprintf(full, sizeof(full), "%s%s", m->inside, name) >= (int)sizeof(full))
        return NULL;
    return SDL_bsearch(&(ModFile){.name = full}, m->files, m->file_count, sizeof(*m->files), by_name);
}

/* A stored file of an archive, as a stream of its own */
typedef struct { SDL_IOStream *f; Sint64 from, size, at; } Part;

static Sint64 SDLCALL part_size(void *data) { return ((Part *)data)->size; }
static Sint64 SDLCALL part_seek(void *data, Sint64 by, SDL_IOWhence whence)
{
    Part *p = data;
    const Sint64 to = by + (whence == SDL_IO_SEEK_CUR ? p->at : whence == SDL_IO_SEEK_END ? p->size : 0);
    if (to < 0 || SDL_SeekIO(p->f, p->from + SDL_min(to, p->size), SDL_IO_SEEK_SET) < 0)
        return -1;
    return p->at = SDL_min(to, p->size);
}
static size_t SDLCALL part_read(void *data, void *out, size_t size, SDL_IOStatus *status)
{
    Part *p = data;
    const size_t left = (size_t)SDL_min((Uint64)(p->size - p->at), (Uint64)size), got = left ? SDL_ReadIO(p->f, out, left) : 0;
    p->at += got;
    if (got < size)
        *status = got < left ? SDL_IO_STATUS_ERROR : SDL_IO_STATUS_EOF;
    return got;
}
static bool SDLCALL part_close(void *data)
{
    SDL_CloseIO(((Part *)data)->f);
    SDL_free(data);
    return true;
}
static void SDLCALL free_memory(void *data) { SDL_free(data); }

SDL_IOStream *mod_memory(void *data, size_t size)
{
    if (!size) {                                /* SDL has no empty ones */
        SDL_free(data);
        return SDL_IOFromDynamicMem();
    }
    SDL_IOStream *f = SDL_IOFromConstMem(data, size);
    SDL_SetPointerProperty(SDL_GetIOProperties(f), SDL_PROP_IOSTREAM_MEMORY_FREE_FUNC_POINTER, (void *)free_memory);
    return f;
}

SDL_IOStream *mod_open(const Mod *m, const ModFile *file)
{
    if (!m->archive) {
        char *full = NULL;
        SDL_asprintf(&full, "%s/%s", m->path, file->name);
        SDL_IOStream *f = SDL_IOFromFile(full, "rb");
        SDL_free(full);
        return f;
    }
    enum { HEADER = 30 };
    Uint8 head[HEADER];
    SDL_IOStream *f = SDL_IOFromFile(m->path, "rb");
    if (!f || !read_at(f, file->at, head, HEADER) || u32(head) != 0x04034B50)
        goto bad;
    const Uint64 from = file->at + HEADER + u16(head + 26) + u16(head + 28);
    if (!file->deflated) {
        if (SDL_SeekIO(f, (Sint64)from, SDL_IO_SEEK_SET) < 0)
            goto bad;
        Part *part = SDL_malloc(sizeof(*part));
        *part = (Part){f, (Sint64)from, (Sint64)file->size, 0};
        SDL_IOStreamInterface calls;
        SDL_INIT_INTERFACE(&calls);
        calls.size = part_size, calls.seek = part_seek, calls.read = part_read, calls.close = part_close;
        return SDL_OpenIO(&calls, part);
    }
    Uint8 *packed = SDL_malloc(file->packed + 1), *data = SDL_malloc(file->size + 1);
    const bool good = packed && data && read_at(f, from, packed, file->packed) &&
        desktop_inflate(data, file->size, packed, file->packed) && SDL_crc32(0, data, file->size) == file->checksum;
    SDL_free(packed);
    if (!good) {
        SDL_free(data);
        goto bad;
    }
    SDL_CloseIO(f);
    return mod_memory(data, file->size);
bad:
    SDL_CloseIO(f);
    fprintf(stderr, "Mod %s: %s is damaged\n", m->path, file->name);
    return NULL;
}

void *mod_read(const Mod *m, const char *name, size_t *size)
{
    const ModFile *file = mod_file(m, name);
    SDL_IOStream *f = file ? mod_open(m, file) : NULL;
    return f ? SDL_LoadFile_IO(f, size, true) : NULL;
}

/* mod.json: an object. Only its own texts, numbers and switches matter here, so anything deeper is passed over. */
static const char *space(const char *p) { while (*p && (Uint8)*p <= ' ') p++; return p; }

static const char *text(const char *p, char *out, size_t room)
{
    size_t n = 0;
    if (*p++ != '"')
        return NULL;
    while (*p != '"') {
        char piece[5] = {*p++};
        int length = 1;
        if ((Uint8)piece[0] < ' ' && piece[0] != '\t')  /* also the end of the file */
            return NULL;
        if (piece[0] == '\\') {
            static const char from[] = "\"\\/bfnrt", to[] = "\"\\/   \n  ";
            const char kind = *p, *at = kind ? strchr(from, kind) : NULL;
            if (at) {
                piece[0] = to[at - from], p++;
            } else if (kind == 'u') {
                Uint32 code = 0;
                for (int part = 0; part < 2; part++) {
                    Uint32 unit = 0;
                    for (int i = 0; i < 4; i++) {
                        const char c = p[1 + i];
                        if (!SDL_isxdigit(c))
                            return NULL;
                        unit = unit << 4 | (c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
                    }
                    p += 5;
                    code = part ? 0x10000 + ((code & 0x3FF) << 10) + (unit & 0x3FF) : unit;
                    if (part || unit < 0xD800 || unit > 0xDBFF || p[0] != '\\' || p[1] != 'u')
                        break;
                    p++;
                }
                length = (int)(SDL_UCS4ToUTF8(code ? code : ' ', piece) - piece);
            } else {
                return NULL;
            }
        }
        if (out && n + length < room)
            memcpy(out + n, piece, length), n += length;
        else
            room = 0;                           /* a letter is not cut in two */
    }
    if (out)
        out[n] = 0;
    return p + 1;
}

/* Past a value. NULL if it is none */
static const char *value(const char *p)
{
    int depth = 0;
    do {
        p = space(p);
        if (*p == '"') {
            if (!(p = text(p, NULL, 0)))
                return NULL;
        } else if (*p == '{' || *p == '[') {
            depth++, p++;
        } else if (*p == '}' || *p == ']') {
            depth--, p++;
        } else if (depth && (*p == ',' || *p == ':')) {
            p++;
        } else {
            const size_t n = strcspn(p, " \t\r\n,:{}[]\"");
            if (!n)
                return NULL;
            p += n;
        }
    } while (depth > 0);
    return depth < 0 ? NULL : p;
}

static ModProblem read_info(Mod *m)
{
    size_t size = 0;
    const ModFile *file = mod_file(m, "mod.json");
    if (!file)
        return MOD_NO_INFO;
    char *data = file->size <= LARGEST_INFO ? mod_read(m, "mod.json", &size) : NULL;
    ModProblem problem = MOD_DAMAGED;
    if (!data)
        return problem;
    const char *p = space(strncmp(data, "\xEF\xBB\xBF", 3) ? data : data + 3);
    if (*p++ != '{')
        goto done;
    int format = 0;
    for (p = space(p); *p != '}';) {
        const struct { const char *key; char **to; } texts[] = {
            {"id", &m->id}, {"name", &m->name}, {"version", &m->version}, {"author", &m->author}, {"description", &m->about}};
        char key[32], out[1000];
        if (!(p = text(p, key, sizeof(key))) || *(p = space(p)) != ':')
            goto done;
        p = space(p + 1);
        if (*p == '"') {
            if (!text(p, out, sizeof(out)))
                goto done;
            for (unsigned i = 0; i < SDL_arraysize(texts); i++)
                if (!strcmp(texts[i].key, key) && *out)
                    SDL_free(*texts[i].to), *texts[i].to = SDL_strdup(out);
        } else if (!strcmp(key, "format")) {
            format = SDL_atoi(p);
        } else if (!strcmp(key, "translation")) {
            m->translation = !strncmp(p, "true", 4);
        }
        if (!(p = value(p)))
            goto done;
        p = space(p);
        if (*p == ',')
            p = space(p + 1);
        else if (*p != '}')
            goto done;
    }
    problem = format > FORMAT ? MOD_NEWER : format < 1 ? MOD_DAMAGED : MOD_FINE;
done:
    SDL_free(data);
    return problem;
}

/* People also zip the folder itself. Then everything is one folder deeper. */
static char *find_inside(const Mod *m)
{
    static const char info[] = "mod.json";
    for (int i = 0; m->archive && i < m->file_count; i++) {
        const char *name = m->files[i].name, *slash = strchr(name, '/');
        if (slash && !SDL_strcasecmp(slash + 1, info) && !mod_file(m, info))
            return SDL_strndup(name, slash + 1 - name);
    }
    return SDL_strdup("");
}

static Mod *read_mod(const char *path)
{
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(path, &info) || (info.type != SDL_PATHTYPE_DIRECTORY && info.type != SDL_PATHTYPE_FILE))
        return NULL;
    Mod *m = SDL_calloc(1, sizeof(*m));
    m->path = SDL_strdup(path), m->archive = info.type == SDL_PATHTYPE_FILE, m->inside = SDL_strdup("");
    bool good = m->archive ? mod_list_archive(m) : list_folder(m);
    SDL_qsort(m->files, m->file_count, sizeof(*m->files), by_name);
    if (good) {
        char *inside = find_inside(m);
        SDL_free(m->inside), m->inside = inside;
    }
    m->problem = good ? read_info(m) : MOD_DAMAGED;
    const char *name = path + strlen(path);     /* the file's name stands in for what is not said */
    while (name > path && !strchr("/\\", name[-1]))
        name--;
    if (!m->id)
        m->id = SDL_strdup(name);
    if (!m->name)
        m->name = SDL_strdup(name);
    for (char *c = m->id; *c; c++)              /* it is a line of the file */
        *c = (Uint8)*c < ' ' || *c == '=' ? '-' : *c;
    return m;
}

static void free_mod(Mod *m)
{
    char *const texts[] = {m->path, m->id, m->name, m->version, m->author, m->about, m->inside};
    for (unsigned i = 0; i < SDL_arraysize(texts); i++)
        SDL_free(texts[i]);
    for (int i = 0; i < m->file_count; i++)
        SDL_free(m->files[i].name);
    SDL_free(m->files), SDL_free(m);
}

static bool unchanged(const Mod *a, const Mod *b)
{
    if (strcmp(a->path, b->path) || a->archive != b->archive || a->file_count != b->file_count || strcmp(a->id, b->id))
        return false;
    for (int i = 0; i < a->file_count; i++) {
        const ModFile *x = &a->files[i], *y = &b->files[i];
        if (strcmp(x->name, y->name) || x->at != y->at || x->size != y->size || x->packed != y->packed || x->checksum != y->checksum)
            return false;
    }
    return true;
}

static int find_id(Mod *const *list, int count, const char *id)
{
    for (int i = 0; i < count; i++)
        if (!strcmp(list[i]->id, id))
            return i;
    return -1;
}

static int find_wanted(const char *id)
{
    for (int i = 0; i < wanted_count; i++)
        if (!strcmp(wanted[i].id, id))
            return i;
    return -1;
}

static void want(int at, const char *id, bool on)
{
    wanted = SDL_realloc(wanted, (wanted_count + 1) * sizeof(*wanted));
    memmove(wanted + at + 1, wanted + at, (wanted_count++ - at) * sizeof(*wanted));
    wanted[at].id = SDL_strdup(id), wanted[at].on = on;
}

static void found(const char *path, Mod **list, int *count)
{
    Mod *m = *count < MODS_MOST ? read_mod(path) : NULL;
    if (!m)
        return;
    const int before = find_id(mods, mods_count, m->id);
    if (find_id(list, *count, m->id) >= 0) {
        fprintf(stderr, "Mod %s: another one is called %s too, so it is left out\n", path, m->id);
        free_mod(m);
        return;
    }
    if (before >= 0 && unchanged(mods[before], m))
        free_mod(m), m = mods[before];
    list[(*count)++] = m;
}

static int by_text(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static int by_wanted(const void *a, const void *b)
{
    return find_wanted((*(Mod *const *)a)->id) - find_wanted((*(Mod *const *)b)->id);
}

void mods_scan(void)
{
    static Mod *list[MODS_MOST];
    int count = 0;
    for (int i = 0; i < added_count; i++)
        found(added[i], list, &count);
    for (int i = 0; i < folder_count; i++) {
        int n = 0;
        char **names = SDL_GlobDirectory(folders[i], "*", 0, &n);
        if (names)
            SDL_qsort(names, n, sizeof(*names), by_text);
        for (int k = 0; k < n; k++) {
            char *path = NULL;
            SDL_PathInfo info;
            const char *end = strrchr(names[k], '.');
            SDL_asprintf(&path, "%s/%s", folders[i], names[k]);
            if (names[k][0] != '.' && !strpbrk(names[k], "/\\") && SDL_GetPathInfo(path, &info) &&
                (info.type == SDL_PATHTYPE_DIRECTORY || (end && !SDL_strcasecmp(end, ".zip"))))
                found(path, list, &count);
            SDL_free(path);
        }
        SDL_free(names);
    }
    for (int i = count - 1; i >= 0; i--) {
        if (find_wanted(list[i]->id) < 0)
            want(0, list[i]->id, true);
        list[i]->on = wanted[find_wanted(list[i]->id)].on;
    }
    SDL_qsort(list, count, sizeof(*list), by_wanted);
    memcpy(mods, list, count * sizeof(*list)), mods_count = count;
}

void mods_look_in(const char *folder)
{
    if (folder_count < FOLDERS)
        folders[folder_count++] = SDL_strdup(folder);
}

Mod *mods_add(const char *path)
{
    SDL_PathInfo info;
    if (added_count == MODS_MOST || !SDL_GetPathInfo(path, &info))
        return NULL;
    added[added_count++] = SDL_strdup(path);
    mods_scan();
    for (int i = 0; i < mods_count; i++)
        if (!strcmp(mods[i]->path, path)) {
            mods[i]->on = true, mods_move(i, -i);
            return mods[0];
        }
    return NULL;
}

static bool is_there(int i) { return find_id(mods, mods_count, wanted[i].id) >= 0; }

/* The player's list into `wanted`. A mod that is not there stays behind the one it was behind. */
static void note(void)
{
    if (!wanted_count)
        return;
    __typeof__(wanted) list = SDL_malloc(wanted_count * sizeof(*list));
    int n = 0;
    for (int at = 0; at < wanted_count && !is_there(at); at++)
        list[n++] = wanted[at];
    for (int i = 0; i < mods_count; i++) {
        int at = find_wanted(mods[i]->id);
        wanted[at].on = mods[i]->on;
        do
            list[n++] = wanted[at++];
        while (at < wanted_count && !is_there(at));
    }
    SDL_free(wanted), wanted = list;
}

void mods_move(int from, int by)
{
    const int to = SDL_clamp(from + by, 0, mods_count - 1), step = to < from ? -1 : 1;
    Mod *m = mods[from];
    for (int i = from; i != to; i += step)
        mods[i] = mods[i + step];
    mods[to] = m;
    note();
}

void mods_load(const char *path)
{
    char *data = path ? SDL_LoadFile(path, NULL) : NULL, *rest = NULL;
    for (char *line = data ? SDL_strtok_r(data, "\r\n", &rest) : NULL; line; line = SDL_strtok_r(NULL, "\r\n", &rest)) {
        char *is = strstr(line, " = ");
        if (!is)
            continue;
        *is = 0;
        if (*line && find_wanted(line) < 0)
            want(wanted_count, line, strcmp(is + 3, "off"));
    }
    SDL_free(data);
}

bool mods_save(const char *path)
{
    SDL_IOStream *f = SDL_IOFromFile(path, "wb");
    bool good = f;
    note();
    for (int i = 0; i < wanted_count && good; i++)
        good = SDL_IOprintf(f, "%s = %s\n", wanted[i].id, wanted[i].on ? "on" : "off") > 0;
    return SDL_CloseIO(f) && good;
}

static bool for_game(const Mod *m)
{
    static const char *const names[] = {"eva2.elf.patch", "eva2.strings", "eva2.runtime"};
    for (unsigned i = 0; i < SDL_arraysize(names); i++)
        if (mod_file(m, names[i]))
            return true;
    const size_t n = strlen(m->inside);
    for (int i = 0; i < m->file_count; i++)
        if (!SDL_strncasecmp(m->files[i].name, m->inside, n) && !SDL_strncasecmp(m->files[i].name + n, "disc/", 5))
            return true;
    return false;
}

ModList mods_for_game(bool translations)
{
    ModList list = {.count = 0};
    for (int i = 0; i < mods_count; i++)
        if (mods[i]->on && !mods[i]->problem && (translations || !mods[i]->translation) && for_game(mods[i]))
            list.mod[list.count++] = mods[i];
    return list;
}

bool mods_same(const ModList *a, const ModList *b)
{
    return a->count == b->count && !memcmp(a->mod, b->mod, a->count * sizeof(*a->mod));
}
