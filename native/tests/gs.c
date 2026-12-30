/* Pictures left out by software drawing (gs_late): all others must be as if none had been, unless they have motion blur. */
#include "../desktop/gs.c"
#undef NDEBUG
#undef main
#include <assert.h>

/* The graphics card is not used here, so the linker may leave out the rest of gpu.h, hd.h and motion.h. */
bool motion_on;
void platform_fail(const char *file, int line, const char *what) { fprintf(stderr, "%s:%d: %s\n", file, line, what), abort(); }

enum { SCREEN = 56, DEPTH = 168, SCENE = 280, KEPT = 400, WIDTH = 512, HEIGHT = 448, PICTURES = 60 };
typedef enum { PLAIN, NEVER_CLEARED, BLURRED, KEEPS_ONE, COPIES_ONE, KINDS } Kind;

static u32 seed;
static int chance(int n) { return ((seed = seed * 1103515245 + 12345) >> 16 & 0x7FFF) % n; }

static void target(int page, bool depth)
{
    gs_register(0x4C, page | 8ull << 16 | (GsWord)CT24 << 24);
    gs_register(0x4E, DEPTH | (GsWord)(Z24 & 15) << 24 | (GsWord)!depth << 32);
}

static void corner_at(int x, int y, u32 z, u32 color)
{
    gs_register(1, color | 0x3F800000ull << 32);
    gs_register(3, (x * 16 + 8) | (GsWord)(y * 16 + 8) << 16);
    gs_register(5, x * 16 | (GsWord)y << 20 | (GsWord)z << 32);
}

static void rectangle(int prim, int x0, int y0, int x1, int y1, u32 color)
{
    gs_register(0, SPRITE + 6 + prim), corner_at(x0, y0, 0, color), corner_at(x1, y1, 0, color);
}

/* In strips, as the game does it */
static void clear(void)
{
    gs_register(0x47, 1 << 16 | 1 << 17);
    for (int x = 0; x < WIDTH; x += 32)
        rectangle(0, x, 0, x + 32, HEIGHT, 0x80302010);
}

static void shapes(void)
{
    gs_register(0x47, 1 << 16 | 2 << 17);
    for (int i = 0; i < 30; i++) {
        gs_register(0, 3 | 1 << 3 | (GsWord)chance(2) << 6);
        for (int k = 0; k < 3; k++)
            corner_at(chance(WIDTH), chance(HEIGHT), chance(1 << 20), chance(1 << 15) * 517);
    }
}

/* A whole picture as a texture */
static void copy(int from, int to, bool blend)
{
    target(to, false);
    gs_register(0x47, 1 << 16 | 1 << 17);
    gs_register(6, from * 32 | 8ull << 14 | (GsWord)CT24 << 20 | 9ull << 26 | 9ull << 30 | 1ull << 35);
    rectangle(1 << 4 | blend << 6 | 1 << 8, 0, 0, WIDTH, HEIGHT, 0x80808080);
}

static void picture(Kind kind, int n)
{
    const int blurred = kind == BLURRED && n >= 10 && n < 50;
    target(blurred ? SCENE : SCREEN, true);
    if (kind != NEVER_CLEARED || !n)
        clear();
    shapes();
    if (blurred)
        copy(SCENE, SCREEN, n > 10);
    if (kind == KEEPS_ONE && n % 7 == 3)            /* seen by the next few, so it must be right */
        copy(SCREEN, SCENE, false);
    if (kind == COPIES_ONE && n % 7 == 3)
        gs_register(0x50, SCREEN * 32 | 8 << 16 | (GsWord)KEPT * 32 << 32 | 8ull << 48), gs_register(0x51, 0),
        gs_register(0x52, 256 | 128ull << 32), gs_register(0x53, 2);
    if ((kind == KEEPS_ONE || kind == COPIES_ONE) && n > 3) {
        copy(kind == KEEPS_ONE ? SCENE : KEPT, SCREEN, true);
        target(SCREEN, true), shapes();
    }
}

static u32 shown[2][PICTURES][WIDTH * HEIGHT];
static bool left[PICTURES];

int main(void)
{
    static int count, went;
    gs_init();
    gs_register(0x40, (WIDTH - 1ull) << 16 | (HEIGHT - 1ull) << 48);
    gs_register(0x42, 0 | 1 << 2 | 2 << 4 | 1 << 6 | 64ull << 32);    /* half of each */
    for (Kind kind = 0; kind < KINDS; kind++)
        for (int leave = 0; leave < 2; leave++) {
            u32 other = 7 + kind;
            for (int n = 0; n < PICTURES; n++) {
                other = other * 1103515245 + 12345;
                gs_late = leave && n && (other >> 16 & 3) < 2;
                seed = n * 77 + 1;
                picture(kind, n);
                left[n] = gs_late, count += gs_late, went += gone;
                if (!gs_late)
                    gs_finish(), gs_read32(SCREEN, 8, WIDTH, HEIGHT, shown[leave][n], WIDTH);
                gs_next_picture();
            }
            gs_late = false;
            gs_finish();
            assert(!held_count);
            for (int n = 0; leave && n < PICTURES; n++)
                if (!left[n] && (kind != BLURRED || n < 10 || n >= 50))
                    assert(!memcmp(shown[0][n], shown[1][n], sizeof(shown[0][n])));
        }
    assert(count > 100 && went > 10 && shown[0][20][WIDTH * 200] != shown[0][21][WIDTH * 200 + 100]);
    puts("Software drawing tests passed");
}
