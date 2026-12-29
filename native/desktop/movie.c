/* The opening movie. It is an MPEG-2 program stream with uncompressed sound.
 *
 * The video decoder only does what the movie uses: progressive frames, frame
 * prediction, 4:2:0 color and the second intra table. It stops at anything else.
 * Names of tables and steps are those of ISO/IEC 13818-2. */
#include "movie.h"
#include "disc.h"
#include "sound.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
enum { WIDTH = 512, HEIGHT = 448, SECTOR = 2048 };

static _Noreturn void unsupported(const char *what) { platform_fail(__FILE__, 0, what); }

/* The file, taken apart into video and sound */

static unsigned next_sector, sectors_left;
static struct { u8 *data; size_t at, end, room; } file, video;
static u8 sound[1024];                  /* 512 bytes of the left channel, then the right */
static unsigned sound_at, sound_header; /* header bytes still to skip */

/* Room for `size` more bytes, and some spare for the bit reader. */
static u8 *more_room(void *buffer, size_t size)
{
    __typeof__(file) *b = buffer;
    if (b->end + size + 16 > b->room && b->at) {
        memmove(b->data, b->data + b->at, b->end - b->at);
        b->end -= b->at, b->at = 0;
    }
    if (b->end + size + 16 > b->room) {
        b->room = (b->end + size) * 2 + 16;
        b->data = realloc(b->data, b->room);
        if (!b->data)
            unsupported("out of memory");
    }
    return b->data + b->end;
}

static bool file_has(size_t size)
{
    while (file.end - file.at < size) {
        unsigned n = sectors_left < 64 ? sectors_left : 64;
        if (!n)
            return false;
        disc_read(next_sector, n, more_room(&file, n * SECTOR));
        file.end += n * SECTOR, next_sector += n, sectors_left -= n;
    }
    return true;
}

static void sound_data(const u8 *p, unsigned size)
{
    for (; size && sound_header; size--, p++)
        sound_header--;
    while (size) {
        unsigned n = sizeof(sound) - sound_at < size ? sizeof(sound) - sound_at : size;
        memcpy(sound + sound_at, p, n);
        p += n, size -= n, sound_at += n;
        if (sound_at == sizeof(sound)) {
            short out[512];
            for (int i = 0; i < 256; i++)
                memcpy(&out[i * 2], sound + i * 2, 2), memcpy(&out[i * 2 + 1], sound + 512 + i * 2, 2);
            sound_movie(out, 256);
            sound_at = 0;
        }
    }
}

/* Take one packet of the file. */
static bool demux(void)
{
    if (!file_has(14))
        return false;
    const u8 *p = file.data + file.at;
    if (p[0] || p[1] || p[2] != 1)
        return false;
    if (p[3] == 0xBA) {
        file.at += 14 + (p[13] & 7);
        return true;
    }
    if (p[3] == 0xB9)
        return false;
    unsigned size = p[4] << 8 | p[5], head = 9 + p[8];
    if (!file_has(6 + size))
        return false;
    p = file.data + file.at;
    if (p[3] == 0xE0 && head < 6 + size) {
        memcpy(more_room(&video, 6 + size - head), p + head, 6 + size - head);
        video.end += 6 + size - head;
    } else if (p[3] == 0xBD && head + 4 < 6 + size) {
        sound_data(p + head + 4, 6 + size - head - 4);
    }
    file.at += 6 + size;
    return true;
}

/* A start code and what follows it, up to the next one. False at the end of the video. */
static bool unit(const u8 **data, size_t *size)
{
    size_t length = 4;
    for (;;) {
        while (video.at + length + 3 > video.end)
            if (!demux()) {
                *size = video.end - video.at, *data = video.data + video.at;
                return *size > 4;
            }
        const u8 *start = video.data + video.at, *p = start + length, *last = video.data + video.end - 3;
        while (p <= last && (p[2] > 1 || p[0] || p[1] || p[2] != 1))
            p += p[2] > 1 ? 3 : 1;
        length = p - start;
        if (p <= last) {
            *size = length, *data = start;
            return true;
        }
    }
}

/* Bits */

static const u8 *bits_data;
static size_t bit_at, bit_end;

static inline unsigned peek(int n)      /* up to 25 */
{
    const u8 *p = bits_data + (bit_at >> 3);
    unsigned v = (unsigned)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    return v << (bit_at & 7) >> (32 - n);
}
static inline unsigned get(int n) { unsigned v = peek(n); bit_at += n; return v; }

/* Variable length codes */

typedef struct { short value; u8 length; } Code;
static Code address_codes[2048], type_codes[4][64], pattern_codes[512], motion_codes[1024], dc_codes[2][1024];
static struct { u8 run, level, length; } coefficients[2][1536];         /* tables B.14 and B.15 */
enum { END = 0xFF, ESCAPE = 0xFE };     /* run */

static inline int code(const Code *table, int width)
{
    Code c = table[peek(width)];
    bit_at += c.length ? c.length : width;
    return c.length ? c.value : -1;
}

static void add_code(Code *table, int width, unsigned bits, int length, int value)
{
    for (unsigned i = 0; i < 1u << (width - length); i++)
        table[(bits << (width - length)) + i] = (Code){value, length};
}

/* Codes of up to 10 bits are looked up by 10 bits. Longer ones start with 7 zeros. */
static inline unsigned coefficient_index(unsigned bits16) { return bits16 >= 512 ? bits16 >> 6 : 1024 + bits16; }

/* In macroblock types */
enum { QUANT = 1, FORWARD = 2, BACKWARD = 4, PATTERN = 8, INTRA = 16 };

static void make_tables(void)
{
    static const u8 addresses[33][2] = {
        {1, 1}, {3, 3}, {2, 3}, {3, 4}, {2, 4}, {3, 5}, {2, 5}, {7, 7}, {6, 7}, {11, 8}, {10, 8}, {9, 8}, {8, 8}, {7, 8}, {6, 8},
        {23, 10}, {22, 10}, {21, 10}, {20, 10}, {19, 10}, {18, 10}, {35, 11}, {34, 11}, {33, 11}, {32, 11}, {31, 11}, {30, 11},
        {29, 11}, {28, 11}, {27, 11}, {26, 11}, {25, 11}, {24, 11}
    };
    static const u8 types[][4] = {      /* picture type, bits, length, meaning */
        {1, 1, 1, INTRA}, {1, 1, 2, INTRA | QUANT},
        {2, 1, 1, FORWARD | PATTERN}, {2, 1, 2, PATTERN}, {2, 1, 3, FORWARD}, {2, 3, 5, INTRA}, {2, 2, 5, FORWARD | PATTERN | QUANT},
        {2, 1, 5, PATTERN | QUANT}, {2, 1, 6, INTRA | QUANT},
        {3, 2, 2, FORWARD | BACKWARD}, {3, 3, 2, FORWARD | BACKWARD | PATTERN}, {3, 2, 3, BACKWARD}, {3, 3, 3, BACKWARD | PATTERN},
        {3, 2, 4, FORWARD}, {3, 3, 4, FORWARD | PATTERN}, {3, 3, 5, INTRA}, {3, 2, 5, FORWARD | BACKWARD | PATTERN | QUANT},
        {3, 3, 6, FORWARD | PATTERN | QUANT}, {3, 2, 6, BACKWARD | PATTERN | QUANT}, {3, 1, 6, INTRA | QUANT}
    };
    static const u8 patterns[64][2] = {
        {1, 9}, {11, 5}, {9, 5}, {13, 6}, {13, 4}, {23, 7}, {19, 7}, {31, 8}, {12, 4}, {22, 7}, {18, 7}, {30, 8}, {19, 5}, {27, 8}, {23, 8}, {19, 8},
        {11, 4}, {21, 7}, {17, 7}, {29, 8}, {17, 5}, {25, 8}, {21, 8}, {17, 8}, {15, 6}, {15, 8}, {13, 8}, {3, 9}, {15, 5}, {11, 8}, {7, 8}, {7, 9},
        {10, 4}, {20, 7}, {16, 7}, {28, 8}, {14, 6}, {14, 8}, {12, 8}, {2, 9}, {16, 5}, {24, 8}, {20, 8}, {16, 8}, {14, 5}, {10, 8}, {6, 8}, {6, 9},
        {18, 5}, {26, 8}, {22, 8}, {18, 8}, {13, 5}, {9, 8}, {5, 8}, {5, 9}, {12, 5}, {8, 8}, {4, 8}, {4, 9}, {7, 3}, {10, 5}, {8, 5}, {12, 6}
    };
    static const u8 motions[17][2] = {
        {1, 1}, {1, 2}, {1, 3}, {1, 4}, {3, 6}, {5, 7}, {4, 7}, {3, 7}, {11, 9}, {10, 9}, {9, 9}, {17, 10}, {16, 10}, {15, 10}, {14, 10}, {13, 10}, {12, 10}
    };
    static const unsigned short dc[2][12][2] = {
        {{4, 3}, {0, 2}, {1, 2}, {5, 3}, {6, 3}, {14, 4}, {30, 5}, {62, 6}, {126, 7}, {254, 8}, {510, 9}, {511, 9}},
        {{0, 2}, {1, 2}, {2, 2}, {6, 3}, {14, 4}, {30, 5}, {62, 6}, {126, 7}, {254, 8}, {510, 9}, {1022, 10}, {1023, 10}}
    };
    static const u8 levels[32] = {40, 18, 5, 4, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    static const u8 runs[2][113][2] = { /* by run, then level; escape and end of block last */
        {{3, 2}, {4, 4}, {5, 5}, {6, 7}, {38, 8}, {33, 8}, {10, 10}, {29, 12}, {24, 12}, {19, 12}, {16, 12}, {26, 13}, {25, 13}, {24, 13}, {23, 13},
         {31, 14}, {30, 14}, {29, 14}, {28, 14}, {27, 14}, {26, 14}, {25, 14}, {24, 14}, {23, 14}, {22, 14}, {21, 14}, {20, 14}, {19, 14}, {18, 14}, {17, 14}, {16, 14},
         {24, 15}, {23, 15}, {22, 15}, {21, 15}, {20, 15}, {19, 15}, {18, 15}, {17, 15}, {16, 15},
         {3, 3}, {6, 6}, {37, 8}, {12, 10}, {27, 12}, {22, 13}, {21, 13}, {31, 15}, {30, 15}, {29, 15}, {28, 15}, {27, 15}, {26, 15}, {25, 15}, {19, 16}, {18, 16}, {17, 16}, {16, 16},
         {5, 4}, {4, 7}, {11, 10}, {20, 12}, {20, 13}, {7, 5}, {36, 8}, {28, 12}, {19, 13}, {6, 5}, {15, 10}, {18, 12}, {7, 6}, {9, 10}, {18, 13}, {5, 6}, {30, 12}, {20, 16},
         {4, 6}, {21, 12}, {7, 7}, {17, 12}, {5, 7}, {17, 13}, {39, 8}, {16, 13}, {35, 8}, {26, 16}, {34, 8}, {25, 16}, {32, 8}, {24, 16}, {14, 10}, {23, 16}, {13, 10}, {22, 16}, {8, 10}, {21, 16},
         {31, 12}, {26, 12}, {25, 12}, {23, 12}, {22, 12}, {31, 13}, {30, 13}, {29, 13}, {28, 13}, {27, 13}, {31, 16}, {30, 16}, {29, 16}, {28, 16}, {27, 16}, {1, 6}, {2, 2}},
        {{2, 2}, {6, 3}, {7, 4}, {28, 5}, {29, 5}, {5, 6}, {4, 6}, {123, 7}, {124, 7}, {35, 8}, {34, 8}, {250, 8}, {251, 8}, {254, 8}, {255, 8},
         {31, 14}, {30, 14}, {29, 14}, {28, 14}, {27, 14}, {26, 14}, {25, 14}, {24, 14}, {23, 14}, {22, 14}, {21, 14}, {20, 14}, {19, 14}, {18, 14}, {17, 14}, {16, 14},
         {24, 15}, {23, 15}, {22, 15}, {21, 15}, {20, 15}, {19, 15}, {18, 15}, {17, 15}, {16, 15},
         {2, 3}, {6, 5}, {121, 7}, {39, 8}, {32, 8}, {22, 13}, {21, 13}, {31, 15}, {30, 15}, {29, 15}, {28, 15}, {27, 15}, {26, 15}, {25, 15}, {19, 16}, {18, 16}, {17, 16}, {16, 16},
         {5, 5}, {7, 7}, {252, 8}, {12, 10}, {20, 13}, {7, 5}, {38, 8}, {28, 12}, {19, 13}, {6, 6}, {253, 8}, {18, 12}, {7, 6}, {4, 9}, {18, 13}, {6, 7}, {30, 12}, {20, 16},
         {4, 7}, {21, 12}, {5, 7}, {17, 12}, {120, 7}, {17, 13}, {122, 7}, {16, 13}, {33, 8}, {26, 16}, {37, 8}, {25, 16}, {36, 8}, {24, 16}, {5, 9}, {23, 16}, {7, 9}, {22, 16}, {13, 10}, {21, 16},
         {31, 12}, {26, 12}, {25, 12}, {23, 12}, {22, 12}, {31, 13}, {30, 13}, {29, 13}, {28, 13}, {27, 13}, {31, 16}, {30, 16}, {29, 16}, {28, 16}, {27, 16}, {1, 6}, {6, 4}}
    };
    for (int i = 0; i < 33; i++)
        add_code(address_codes, 11, addresses[i][0], addresses[i][1], i + 1);
    add_code(address_codes, 11, 8, 11, 0);      /* escape: 33 more */
    for (unsigned i = 0; i < sizeof(types) / sizeof(types[0]); i++)
        add_code(type_codes[types[i][0]], 6, types[i][1], types[i][2], types[i][3]);
    for (int i = 0; i < 64; i++)
        add_code(pattern_codes, 9, patterns[i][0], patterns[i][1], i);
    for (int i = 0; i < 17; i++)
        add_code(motion_codes, 10, motions[i][0], motions[i][1], i);
    for (int i = 0; i < 24; i++)
        add_code(dc_codes[i / 12], 10, dc[i / 12][i % 12][0], dc[i / 12][i % 12][1], i % 12);
    for (int t = 0; t < 2; t++)
        for (int i = 0, run = 0, level = 1; i < 113; i++) {
            unsigned length = runs[t][i][1], first = (unsigned)runs[t][i][0] << (16 - length);
            for (unsigned v = first; v < first + (1u << (16 - length)); v += v < 512 ? 1 : 64) {
                unsigned at = coefficient_index(v);
                coefficients[t][at].run = i == 111 ? ESCAPE : i == 112 ? END : run;
                coefficients[t][at].level = level, coefficients[t][at].length = length;
            }
            if (run < 32 && ++level > levels[run])
                run++, level = 1;
        }
}

/* Pictures */

typedef struct { u8 y[HEIGHT][WIDTH], c[2][HEIGHT / 2][WIDTH / 2]; } Frame;
static Frame *frames[3], *older, *newer, *current;      /* older, newer: what others are predicted from */
static int picture_type, f_code[2][2];
static u8 intra_matrix[64], other_matrix[64];           /* in zigzag order */
static bool in_picture, last_shown;

static const u8 zigzag[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63
};

static inline u8 limit(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* The inverse transform, rows then columns, added to the picture. */
static void transform(int *b, u8 *out, int stride, bool add)
{
    enum { W1 = 2841, W2 = 2676, W3 = 2408, W5 = 1609, W6 = 1108, W7 = 565 };       /* 2048 sqrt(2) cos(n pi / 16) */
    for (int i = 0; i < 8; i++) {
        int *r = b + i * 8;
        int x1 = r[4] * 2048, x2 = r[6], x3 = r[2], x4 = r[1], x5 = r[7], x6 = r[5], x7 = r[3];
        if (!(x1 | x2 | x3 | x4 | x5 | x6 | x7)) {
            for (int k = 7; k >= 0; k--)
                r[k] = r[0] * 8;
            continue;
        }
        int x0 = r[0] * 2048 + 128, x8 = W7 * (x4 + x5);
        x4 = x8 + (W1 - W7) * x4, x5 = x8 - (W1 + W7) * x5;
        x8 = W3 * (x6 + x7), x6 = x8 - (W3 - W5) * x6, x7 = x8 - (W3 + W5) * x7;
        x8 = x0 + x1, x0 -= x1;
        x1 = W6 * (x3 + x2), x2 = x1 - (W2 + W6) * x2, x3 = x1 + (W2 - W6) * x3;
        x1 = x4 + x6, x4 -= x6, x6 = x5 + x7, x5 -= x7;
        x7 = x8 + x3, x8 -= x3, x3 = x0 + x2, x0 -= x2;
        x2 = (181 * (x4 + x5) + 128) >> 8, x4 = (181 * (x4 - x5) + 128) >> 8;
        r[0] = (x7 + x1) >> 8, r[1] = (x3 + x2) >> 8, r[2] = (x0 + x4) >> 8, r[3] = (x8 + x6) >> 8;
        r[4] = (x8 - x6) >> 8, r[5] = (x0 - x4) >> 8, r[6] = (x3 - x2) >> 8, r[7] = (x7 - x1) >> 8;
    }
    for (int i = 0; i < 8; i++) {
        int *r = b + i;
        int x1 = r[32] * 256, x2 = r[48], x3 = r[16], x4 = r[8], x5 = r[56], x6 = r[40], x7 = r[24];
        int x0 = r[0] * 256 + 8192, x8 = W7 * (x4 + x5) + 4;
        x4 = (x8 + (W1 - W7) * x4) >> 3, x5 = (x8 - (W1 + W7) * x5) >> 3;
        x8 = W3 * (x6 + x7) + 4, x6 = (x8 - (W3 - W5) * x6) >> 3, x7 = (x8 - (W3 + W5) * x7) >> 3;
        x8 = x0 + x1, x0 -= x1;
        x1 = W6 * (x3 + x2) + 4, x2 = (x1 - (W2 + W6) * x2) >> 3, x3 = (x1 + (W2 - W6) * x3) >> 3;
        x1 = x4 + x6, x4 -= x6, x6 = x5 + x7, x5 -= x7;
        x7 = x8 + x3, x8 -= x3, x3 = x0 + x2, x0 -= x2;
        x2 = (181 * (x4 + x5) + 128) >> 8, x4 = (181 * (x4 - x5) + 128) >> 8;
        const int v[8] = {x7 + x1, x3 + x2, x0 + x4, x8 + x6, x8 - x6, x0 - x4, x3 - x2, x7 - x1};
        for (int k = 0; k < 8; k++)
            out[k * stride + i] = limit((v[k] >> 14) + (add ? out[k * stride + i] : 0));
    }
}

static void block(int number, bool intra, int scale, int *dc, u8 *out, int stride)
{
    int b[64] = {0}, i = 0, sum = 0;
    const u8 *matrix = intra ? intra_matrix : other_matrix;
    if (intra) {
        int color = number < 4 ? 0 : number - 3, size = code(dc_codes[color > 0], 10);
        if (size > 0) {
            int v = get(size);
            dc[color] += v >> (size - 1) ? v : v - (1 << size) + 1;
        }
        b[0] = sum = dc[color] * 8, i = 1;
    }
    while (bit_at < bit_end) {
        unsigned bits = peek(17), at = coefficient_index(bits >> 1);
        int run = coefficients[intra][at].run, level = coefficients[intra][at].level, length = coefficients[intra][at].length;
        if (!intra && i == 0 && bits >> 16) {
            run = 0, level = bits >> 15 & 1 ? -1 : 1, bit_at += 2;      /* the first one has a shorter code */
        } else if (run == END) {
            bit_at += length;
            break;
        } else if (run == ESCAPE) {
            bit_at += 6;
            run = get(6), level = (int)(get(12) << 20) >> 20;
        } else if (!length) {
            bit_at = bit_end;
            break;
        } else {
            level = bits >> (16 - length) & 1 ? -level : level, bit_at += length + 1;
        }
        i += run;
        if (i > 63)
            break;
        int v = intra ? level * matrix[i] * scale / 16 : (level * 2 + (level > 0 ? 1 : -1)) * matrix[i] * scale / 32;
        v = v > 2047 ? 2047 : v < -2048 ? -2048 : v;
        b[zigzag[i++]] = v, sum += v;
    }
    if (!(sum & 1))
        b[63] ^= 1;
    transform(b, out, stride, !intra);
}

/* A predicted square. x, y: in half pixels. */
static void predict(const u8 *from, int stride, int width, int height, int x, int y, int size, u8 *out, bool average)
{
    x = x < 0 ? 0 : x > (width - size) * 2 ? (width - size) * 2 : x;
    y = y < 0 ? 0 : y > (height - size) * 2 ? (height - size) * 2 : y;
    int right = x & 1, below = y & 1 ? stride : 0;
    const u8 *p = from + (y >> 1) * stride + (x >> 1);
    for (int j = 0; j < size; j++, p += stride, out += stride)
        for (int i = 0; i < size; i++) {
            int v = right && below ? (p[i] + p[i + 1] + p[i + below] + p[i + below + 1] + 2) >> 2 : (p[i] + p[i + right + below] + 1) >> 1;
            out[i] = average ? (out[i] + v + 1) >> 1 : v;
        }
}

static void predict_macroblock(int mx, int my, int type, int vector[2][2])
{
    bool average = false;
    for (int s = 0; s < 2; s++) {
        const Frame *from = s || picture_type == 2 ? newer : older;
        if (!(type & (s ? BACKWARD : FORWARD)))
            continue;
        int x = vector[s][0], y = vector[s][1];
        predict(from->y[0], WIDTH, WIDTH, HEIGHT, mx * 32 + x, my * 32 + y, 16, &current->y[my * 16][mx * 16], average);
        for (int k = 0; k < 2; k++)
            predict(from->c[k][0], WIDTH / 2, WIDTH / 2, HEIGHT / 2, mx * 16 + x / 2, my * 16 + y / 2, 8, &current->c[k][my * 8][mx * 8], average);
        average = true;
    }
}

static void read_vector(int s, int *vector)
{
    for (int k = 0; k < 2; k++) {
        int n = code(motion_codes, 10), bits = f_code[s][k] - 1, range = 16 << bits, v = 0;
        if (n > 0) {
            bool negative = get(1);
            v = ((n - 1) << bits) + (bits ? get(bits) : 0) + 1;
            v = negative ? -v : v;
        }
        v += vector[k];
        vector[k] = v < -range ? v + range * 2 : v >= range ? v - range * 2 : v;
    }
}

static void slice(const u8 *data, size_t size)
{
    static const u8 scales[32] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22, 24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112};
    int my = data[3] - 1, mx = -1, vector[2][2] = {{0}}, dc[3] = {128, 128, 128}, last = 0;
    if (my >= HEIGHT / 16 || (picture_type > 1 && !newer) || (picture_type > 2 && !older))
        return;
    bits_data = data, bit_at = 32, bit_end = size * 8;
    int scale = scales[get(5)];
    if (get(1)) {                       /* extra information */
        get(8);
        while (get(1) && bit_at < bit_end)
            get(8);
    }
    while (bit_at < bit_end && peek(23)) {
        int step = 0, n;
        while ((n = code(address_codes, 11)) == 0)
            step += 33;
        if (n < 0)
            return;
        step += n;
        if (mx < 0) {
            mx += step;
        } else {
            for (; step > 1 && ++mx < WIDTH / 16; step--) {     /* skipped */
                dc[0] = dc[1] = dc[2] = 128;
                if (picture_type == 2)
                    memset(vector, 0, sizeof(vector)), last = FORWARD;
                predict_macroblock(mx, my, last, vector);
            }
            mx++;
        }
        int type = code(type_codes[picture_type], 6);
        if (type < 0 || mx >= WIDTH / 16)
            return;
        if (type & QUANT)
            scale = scales[get(5)];
        if (type & FORWARD)
            read_vector(0, vector[0]);
        if (type & BACKWARD)
            read_vector(1, vector[1]);
        int pattern = type & INTRA ? 63 : type & PATTERN ? code(pattern_codes, 9) : 0;
        if (type & INTRA) {
            memset(vector, 0, sizeof(vector));
        } else {
            dc[0] = dc[1] = dc[2] = 128;
            if (picture_type == 2 && !(type & FORWARD))
                memset(vector, 0, sizeof(vector)), type |= FORWARD;
            predict_macroblock(mx, my, type, vector);
        }
        last = type & (FORWARD | BACKWARD);
        for (int i = 0; i < 6; i++)
            if (pattern & 32 >> i) {
                if (i < 4)
                    block(i, type & INTRA, scale, dc, &current->y[my * 16 + (i >> 1) * 8][mx * 16 + (i & 1) * 8], WIDTH);
                else
                    block(i, type & INTRA, scale, dc, &current->c[i - 4][my * 8][mx * 8], WIDTH / 2);
            }
    }
}

static void sequence(void)
{
    static const u8 usual[64] = {
        8, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27, 27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
        29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34, 35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83
    };
    if (get(12) != WIDTH || get(12) != HEIGHT)
        unsupported("movie size");
    bit_at += 8 + 18 + 1 + 10 + 1;
    memcpy(intra_matrix, usual, 64), memset(other_matrix, 16, 64);
    if (get(1))
        for (int i = 0; i < 64; i++)
            intra_matrix[i] = get(8);
    if (get(1))
        for (int i = 0; i < 64; i++)
            other_matrix[i] = get(8);
}

static void extension(void)
{
    int kind = get(4);
    if (kind == 1) {
        bit_at += 8;
        if (get(3) != 5)                /* progressive, 4:2:0 */
            unsupported("movie format");
    } else if (kind == 8) {
        for (int i = 0; i < 4; i++)
            f_code[i / 2][i % 2] = get(4);
        /* 8-bit DC, whole frames, frame prediction, second scale and intra tables, zigzag */
        if (get(4) != 3 || (get(7) & 63) != 0x2C)
            unsupported("movie picture format");
    } else if (kind == 3) {
        unsupported("movie quantizer matrices");
    }
}

/* Decode up to the next picture to show. */
static const Frame *next_frame(void)
{
    const u8 *data;
    size_t size;
    for (;;) {
        bool more = unit(&data, &size);
        int start = more ? data[3] : 0xB7;
        if (in_picture && (start == 0 || start == 0xB3 || start >= 0xB7)) {
            in_picture = false;
            if (picture_type == 3)
                return current;
            older = newer, newer = current;
            if (older)
                return older;
            continue;
        }
        if (!more) {
            if (last_shown)
                return NULL;
            last_shown = true;
            return newer;
        }
        bits_data = data, bit_at = 32, bit_end = size * 8;
        if (start == 0) {
            get(10), picture_type = get(3), in_picture = true;
            if (picture_type < 1 || picture_type > 3)
                unsupported("movie picture type");
            for (int i = 0; i < 3; i++)
                if (frames[i] != older && frames[i] != newer)
                    current = frames[i];
        } else if (start == 0xB3) {
            sequence();
        } else if (start == 0xB5) {
            extension();
        } else if (start < 0xB0 && in_picture) {
            slice(data, size);
        }
        video.at += size;
    }
}

/* Playing */

static unsigned picture[WIDTH * HEIGHT];
static bool is_open, showing;

CROSS void desktop_movie_open(unsigned lsn, unsigned size)
{
    static bool made;
    if (!made)
        make_tables(), made = true;
    for (int i = 0; i < 3; i++)
        frames[i] = calloc(1, sizeof(Frame));
    if (!frames[0] || !frames[1] || !frames[2])
        unsupported("out of memory");
    next_sector = lsn, sectors_left = (size + SECTOR - 1) / SECTOR;
    file.at = file.end = video.at = video.end = 0;
    sound_at = 0, sound_header = 40;
    older = newer = NULL, in_picture = last_shown = showing = false, is_open = true;
}

CROSS int desktop_movie_next(void)
{
    const Frame *f = next_frame();
    if (!f)
        return 0;
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++) {       /* BT.601, as the PS2's decoder */
            int l = 298 * (f->y[y][x] - 16) + 128, b = f->c[0][y / 2][x / 2] - 128, r = f->c[1][y / 2][x / 2] - 128;
            picture[y * WIDTH + x] = limit((l + 409 * r) >> 8) | limit((l - 100 * b - 208 * r) >> 8) << 8 |
                                     limit((l + 516 * b) >> 8) << 16 | 0xFF000000;
        }
    if (!showing)
        sound_movie_play(true);
    showing = true;
    return 1;
}

CROSS void desktop_movie_close(void)
{
    sound_movie_play(false);
    for (int i = 0; i < 3; i++)
        free(frames[i]), frames[i] = NULL;
    free(file.data), free(video.data);
    memset(&file, 0, sizeof(file)), memset(&video, 0, sizeof(video));
    is_open = showing = false;
}

static int aside;
void movie_aside(int on) { aside = on; }

const unsigned *movie_picture(int *width, int *height)
{
    *width = WIDTH, *height = HEIGHT;
    return is_open && showing && !aside ? picture : NULL;
}
