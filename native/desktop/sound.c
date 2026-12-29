/* The sound hardware and Sony's sound driver: IOP and SPU memory, instrument
 * banks, sequences, sound effects, streamed music and voice clips.
 *
 * Volumes, panning, pitch and vibrato follow the driver on the disc
 * (MODHSYN.IRX). Everything is mixed at the PS2's 48000 Hz. */
#include "disc.h"
#include "platform.h"
#include <SDL3/SDL.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "keep.h"
#include "sound.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

static SDL_Mutex *lock;

/* IOP and SPU memory */

typedef struct { u32 data, addr, size, mode; } Transfer;
enum { IOP_SIZE = 0x200000, SPU_SIZE = 0x200000, IOP_START = 0x100000, BLOCKS = 64 };

static u8 iop[IOP_SIZE], spu[SPU_SIZE];
static struct { u32 at, size; } used[BLOCKS];
static int used_count;

CROSS int sceSifAllocSysMemory(int type, int size, int addr)
{
    u32 at = IOP_START, room = (size + 255u) & ~255u;
    int i = 0;
    (void)type, (void)addr;
    for (; i < used_count && used[i].at - at < room; i++)
        at = used[i].at + used[i].size;
    if (at + room > IOP_SIZE || used_count == BLOCKS)
        return 0;
    memmove(&used[i + 1], &used[i], (used_count++ - i) * sizeof(used[0]));
    used[i].at = at, used[i].size = room;
    return at;
}

CROSS int sceSifFreeSysMemory(u32 at)
{
    for (int i = 0; i < used_count; i++)
        if (used[i].at == at) {
            memmove(&used[i], &used[i + 1], (--used_count - i) * sizeof(used[0]));
            return 0;
        }
    return -1;
}
CROSS int sceSifAllocIopHeap(int size) { return sceSifAllocSysMemory(0, size, 0); }
CROSS int sceSifFreeIopHeap(u32 at) { return sceSifFreeSysMemory(at); }

CROSS int sceSifSetDma(const Transfer *t, int count)
{
    SDL_LockMutex(lock);
    for (int i = 0; i < count; i++)
        if (t[i].addr < IOP_SIZE && t[i].size <= IOP_SIZE - t[i].addr)
            memcpy(iop + t[i].addr, (const void *)(uintptr_t)t[i].data, t[i].size);
    SDL_UnlockMutex(lock);
    return 1;
}
CROSS int sceSifDmaStat(int id) { (void)id; return -1; }

/* Copy from IOP to SPU memory. Returns the size, as the driver does. */
CROSS int func_001ABB58(int channel, u32 from, u32 to, u32 size)
{
    (void)channel;
    SDL_LockMutex(lock);
    if (from < IOP_SIZE && size <= IOP_SIZE - from && to < SPU_SIZE && size <= SPU_SIZE - to)
        memcpy(spu + to, iop + from, size);
    SDL_UnlockMutex(lock);
    return size;
}

/* ADPCM: 16-byte blocks of 28 samples */

typedef struct {
    int last, before;                   /* the last two samples */
    short out[31];                      /* the block after 3 samples of the one before */
    u32 at;                             /* place in `out`, 12 bits of fraction */
} Decoder;

static void decode(Decoder *d, const u8 *in)
{
    static const signed char k0[8] = {0, 60, 115, 98, 122}, k1[8] = {0, 0, -52, -55, -60};
    int shift = in[0] & 15, f = in[0] >> 4 & 7;
    shift = shift > 12 ? 9 : shift;
    memmove(d->out, d->out + 28, 3 * sizeof(short));
    for (int i = 0; i < 28; i++) {
        int s = (short)((in[2 + i / 2] >> (i & 1) * 4 & 15) << 12) >> shift;
        s += (d->last * k0[f] + d->before * k1[f] + 32) >> 6;
        s = s > 32767 ? 32767 : s < -32768 ? -32768 : s;
        d->before = d->last, d->last = s, d->out[3 + i] = s;
    }
}

/* The hardware smooths between samples with a bell curve over 4 of them. */
static float bell[256][4];

static void make_bell(void)
{
    for (int i = 0; i < 256; i++) {
        float sum = 0, x = i / 256.0f;
        for (int k = 0; k < 4; k++)
            sum += bell[i][k] = expf(-(x + 1 - k) * (x + 1 - k) / 0.64f);
        for (int k = 0; k < 4; k++)
            bell[i][k] /= sum;
    }
}

static inline float smooth(const Decoder *d)
{
    const short *s = d->out + (d->at >> 12);
    const float *b = bell[d->at >> 4 & 255];
    return s[0] * b[0] + s[1] * b[1] + s[2] * b[2] + s[3] * b[3];
}

/* Instrument banks */

typedef struct { u32 head, size, body; bool live; } Bank;
enum { BANKS = 16, TRACKS = 32, VOICES = 64, CHUNK = 48 };       /* CHUNK: 1 ms */
static Bank banks[BANKS];

static u32 word(u32 at) { u32 v = 0; if (at <= IOP_SIZE - 4) memcpy(&v, iop + at, 4); return v; }
static u32 half(u32 at) { return at <= IOP_SIZE - 2 ? iop[at] | iop[at + 1] << 8 : 0; }
static const u8 *bytes(u32 at) { static const u8 none[64]; return at <= IOP_SIZE - 64 ? iop + at : none; }

/* Entry `n` of a part of the bank: 16 programs, 20 sample sets, 24 samples, 28 waves. */
static u32 entry(const Bank *b, int part, u32 n)
{
    u32 at = word(b->head + 0x14 + part);
    if (at == 0xFFFFFFFF || at >= b->size)
        return 0;
    at += b->head;
    if (n > word(at + 12))
        return 0;
    u32 offset = word(at + 16 + n * 4);
    return offset == 0xFFFFFFFF ? 0 : at + offset;
}

/* Voices */

enum { ATTACK, DECAY, SUSTAIN, RELEASE };
enum { OWN = 1 << 16 };                 /* the id of the bar's and the settings' own sounds. The game's are smaller */
typedef struct {
    bool on, held, end;
    bool own;                           /* of the bar or the settings, not of the game */
    int track, channel, key, id;        /* id: sound effects; -1 for a sequence */
    u32 wave, loop;                     /* SPU addresses */
    Decoder in;
    int stage, level, wait;
    u16 adsr1, adsr2;
    bool wet;
    int volume, pan;                    /* of the instrument: 14 bits, 64 is the middle */
    float pitch, rate;                  /* semitones, and speed at semitone 0 */
    float bend_down, bend_up;
    float vibrato, vibrato_wheel, tremolo;
    int vibrato_wave, tremolo_wave;
    float vibrato_ms, tremolo_ms, delay_ms, fade_ms, age_ms;
    float left, right;
    u32 step;
} Voice;
static Voice voices[VOICES];

typedef struct { int program, volume, expression, pan, bend, wheel; bool hold; } Channel;   /* 128 is full */
typedef struct {
    int bank;                           /* -1: none */
    int volume, heard;                  /* 128 is full. A stopped song's notes keep the volume last heard */
    int sequence;                       /* -1: none */
    bool playing;
    u32 at, loop_at;                    /* reading place */
    int status, loop_status;
    bool no_delta, loop_no_delta, looping;
    double wait, tick_ms;               /* until the next event, in ticks */
    int division;
    Channel channel[16];
} Track;
static Track tracks[TRACKS];

typedef struct { u32 at, size; bool live; } Sequence;
static Sequence sequences[BANKS];

/* The envelope: how fast it moves, and which way. */
static void envelope(Voice *v)
{
    int rate, step, goal;
    bool curved, falls;
    switch (v->stage) {
    case ATTACK: curved = v->adsr1 >> 15, falls = false, rate = v->adsr1 >> 8 & 127, goal = 32767; break;
    case DECAY: curved = true, falls = true, rate = (v->adsr1 >> 4 & 15) << 2, goal = ((v->adsr1 & 15) + 1) * 2048; break;
    case SUSTAIN: curved = v->adsr2 >> 15, falls = v->adsr2 >> 14 & 1, rate = v->adsr2 >> 6 & 127, goal = falls ? 0 : 32767; break;
    default: curved = v->adsr2 >> 5 & 1, falls = true, rate = (v->adsr2 & 31) << 2, goal = 0; break;
    }
    if (rate == 127 || (v->stage == SUSTAIN && v->level == goal))
        return;
    int shift = rate >> 2, cycles = 1 << (shift > 11 ? shift - 11 : 0);
    step = (falls ? (v->stage == DECAY || v->stage == RELEASE ? -8 : -8 + (rate & 3)) : 7 - (rate & 3)) * (1 << (shift < 11 ? 11 - shift : 0));
    if (curved && !falls && v->level > 0x6000)
        cycles *= 4;
    if (curved && falls)
        step = step * v->level >> 15;
    if (++v->wait < cycles)
        return;
    v->wait = 0;
    v->level += step;
    v->level = v->level < 0 ? 0 : v->level > 32767 ? 32767 : v->level;
    if (v->stage == ATTACK && v->level >= goal) v->stage = DECAY;
    else if (v->stage == DECAY && v->level <= goal) v->stage = SUSTAIN;
    else if (v->stage == RELEASE && v->level == 0) v->on = false;
}

static float wave(int kind, float turns)
{
    turns -= floorf(turns);
    switch (kind) {
    case 1: return turns * 2 - 1;
    case 2: return 1 - turns * 2;
    case 3: return turns < 0.25f ? turns * 4 : turns < 0.75f ? 2 - turns * 4 : turns * 4 - 4;
    case 4: return turns < 0.5f ? 1 : -1;
    case 5: return rand() / (RAND_MAX / 2.0f) - 1;
    case 6: return sinf(turns * 6.2831853f);
    default: return 0;
    }
}

static const Channel plain = {0, 128, 128, 64, 0, 0, false};

/* Set a voice's pitch and volume, once per millisecond. */
static void update(Voice *v)
{
    const Track *t = &tracks[v->track];
    const Channel *c = v->id >= 0 ? &plain : &t->channel[v->channel];
    float bend = c->bend / 8192.0f, pitch = v->pitch + bend * (bend < 0 ? v->bend_down : v->bend_up);
    float volume = v->volume * (c->volume / 128.0f) * (c->expression / 128.0f) * (t->heard / 128.0f);
    float lfo_age = v->age_ms - v->delay_ms, strength = lfo_age < 0 ? 0 : lfo_age < v->fade_ms ? lfo_age / v->fade_ms : 1;
    if (v->vibrato_wave && strength > 0)
        pitch += wave(v->vibrato_wave, lfo_age / v->vibrato_ms) * strength * (v->vibrato + v->vibrato_wheel * c->wheel / 128);
    if (v->tremolo_wave && strength > 0)
        volume *= 1 + wave(v->tremolo_wave, lfo_age / v->tremolo_ms) * strength * v->tremolo;
    v->age_ms += 1;
    float step = v->rate * 4096 * exp2f(pitch / 12);
    v->step = step > 0x3FFF ? 0x3FFF : (u32)step;
    /* The far side gets quieter and the near side stays full. */
    int pan = v->pan + (c->pan > 127 ? 127 : c->pan) - 128;
    pan = pan > 63 ? 63 : pan < -63 ? -63 : pan;
    v->left = volume * (pan > 0 ? (63 - pan) / 63.0f : 1) / 16384;
    v->right = volume * (pan < 0 ? (63 + pan) / 63.0f : 1) / 16384;
}

static void play_sample(const Bank *b, int track, int channel, int id, const u8 *program, const u8 *split, const u8 *sample, int velocity, int key, int pan)
{
    Voice *v = NULL;
    u32 info = entry(b, 28, sample[0] | sample[1] << 8);
    if (!info)
        return;
    for (int i = 0; i < VOICES; i++) {  /* a free voice, or the quietest one ending */
        if (!voices[i].on) {
            v = &voices[i];
            break;
        }
        if (!v || (voices[i].stage == RELEASE) > (v->stage == RELEASE) ||
            ((voices[i].stage == RELEASE) == (v->stage == RELEASE) && voices[i].level < v->level))
            v = &voices[i];
    }
    memset(v, 0, sizeof(*v));
    v->on = true, v->track = track, v->channel = channel, v->key = key, v->id = id, v->own = id == OWN;
    v->wave = v->loop = b->body + word(info);
    v->in.at = 28 << 12;                /* decode on the first step */
    v->adsr1 = sample[18] | sample[19] << 8, v->adsr2 = sample[20] | sample[21] << 8;
    v->wet = sample[41] & 12;
    v->volume = program[6] * split[16] * sample[16] / 128 * velocity / 128;
    v->pan = program[7] + split[17] + sample[13] - 128 + pan - 64;
    v->rate = half(info + 4) / 48000.0f;
    v->pitch = key - sample[11] + (signed char)program[8] + (signed char)split[18] +
               ((signed char)program[9] + (signed char)split[19] + (signed char)sample[12]) / 128.0f;
    v->bend_down = (split[6] | split[7] << 8) / 128.0f, v->bend_up = (split[8] | split[9] << 8) / 128.0f;
    if (sample[40] & 7 || program[14] || program[15]) {
        v->vibrato_wave = program[14] & 7, v->tremolo_wave = program[15] & 7;
        v->vibrato_ms = (program[20] | program[21] << 8) + 0.001f, v->tremolo_ms = (program[22] | program[23] << 8) + 0.001f;
        v->vibrato = (short)(program[24] | program[25] << 8) / 128.0f, v->vibrato_wheel = (short)(program[28] | program[29] << 8) / 128.0f;
        v->tremolo = (signed char)program[32] / 128.0f;
        v->delay_ms = sample[32] | sample[33] << 8, v->fade_ms = sample[34] | sample[35] << 8;
    }
    update(v);
}

static void note_on(int track, int channel, int id, int program, int key, int velocity, int pan)
{
    int n = tracks[track].bank;
    if (n < 0 || !banks[n].live)
        return;
    const Bank *b = &banks[n];
    u32 at = entry(b, 16, program);
    if (!at)
        return;
    const u8 *p = bytes(at);
    for (int i = 0; i < p[4]; i++) {
        const u8 *split = bytes(at + word(at) + i * p[5]);
        if (key < (split[2] & 127) || key > (split[4] & 127))
            continue;
        u32 set = entry(b, 20, split[0] | split[1] << 8);
        if (!set)
            continue;
        const u8 *s = bytes(set);
        int force = s[0] == 2 ? velocity * velocity / 127 : velocity;
        for (int k = 0; k < s[3]; k++) {
            u32 sample = entry(b, 24, half(set + 4 + k * 2));
            const u8 *q = bytes(sample);
            if (sample && velocity >= (q[2] & 127) && velocity <= (q[4] & 127))
                play_sample(b, track, channel, id, p, split, q, force, key, pan);
        }
    }
}

static void note_off(int track, int channel, int id, int key)
{
    for (Voice *v = voices; v < voices + VOICES; v++)
        if (v->on && v->track == track && v->channel == channel && v->key == key && v->id == id && v->stage != RELEASE) {
            if (id < 0 && tracks[track].channel[channel].hold)
                v->held = true;
            else
                v->stage = RELEASE, v->wait = 0;
        }
}

static void silence(int track, bool at_once)
{
    for (Voice *v = voices; v < voices + VOICES; v++)
        if (v->on && v->track == track) {
            v->stage = RELEASE;
            if (at_once)
                v->on = false;
        }
}

/* Sequences: MIDI events, but a set top bit on an event's last byte means that
 * the next one follows at once. */

static int read_byte(Track *t) { return t->at < IOP_SIZE ? iop[t->at++] : 0; }

static void read_delta(Track *t)
{
    u32 n = 0;
    int c;
    if (t->no_delta) {
        t->no_delta = false;
        return;
    }
    do {
        c = read_byte(t);
        n = n << 7 | (c & 127);
    } while (c & 128 && t->at < IOP_SIZE);
    t->wait += n;
}

static int read_last(Track *t)
{
    int c = read_byte(t);
    t->no_delta = c & 128;
    return c & 127;
}

static void start(Track *t)
{
    const Sequence *s = t->sequence >= 0 ? &sequences[t->sequence] : NULL;
    if (!s || !s->live)
        return;
    u32 part = word(s->at + 0x24);
    if (part >= s->size)
        return;
    part += s->at;
    u32 song = part + word(part + 16);
    t->division = half(song + 4), t->at = song + word(song);
    t->division = t->division ? t->division : 480;
    t->tick_ms = 500.0 / t->division;
    t->wait = 0, t->status = 0, t->no_delta = t->looping = false, t->loop_at = 0;
    for (int i = 0; i < 16; i++)
        t->channel[i] = plain;
    t->playing = true, t->heard = t->volume;
    read_delta(t);
}

static void control(Track *t, int n, int what, int value)
{
    Channel *c = &t->channel[n];
    switch (what) {
    case 1: c->wheel = value * 128 / 127; break;
    case 7: c->volume = value * 128 / 127; break;
    case 10: c->pan = value; break;
    case 11: c->expression = value * 128 / 127; break;
    case 64:
        c->hold = value >= 64;
        for (Voice *v = voices; !c->hold && v < voices + VOICES; v++)
            if (v->on && v->held && &tracks[v->track] == t && v->channel == n && v->id < 0)
                v->held = false, v->stage = RELEASE, v->wait = 0;
        break;
    case 99:                            /* 0: the loop starts here. 1: it ends */
        if (value == 0)
            t->loop_at = t->at, t->loop_status = t->status, t->loop_no_delta = t->no_delta;
        t->looping = value == 1;
        break;
    case 38:
        if (t->looping && t->loop_at)
            t->at = t->loop_at, t->status = t->loop_status, t->no_delta = t->loop_no_delta;
        t->looping = false;
        break;
    }
}

static void event(int track)
{
    Track *t = &tracks[track];
    int s = t->at < IOP_SIZE ? iop[t->at] : 0xFF, a;
    if (s & 128)
        t->status = s, t->at++;
    s = t->status;
    int n = s & 15;
    switch (s >> 4) {
    case 8: a = read_last(t); note_off(track, n, -1, a); break;
    case 9: {
        a = read_byte(t);
        int velocity = read_last(t);
        if (velocity)
            note_on(track, n, -1, t->channel[n].program, a, velocity, 64);
        else
            note_off(track, n, -1, a);
        break;
    }
    case 11: a = read_byte(t); control(t, n, a, read_last(t)); break;
    case 12: t->channel[n].program = read_last(t); break;
    case 14: a = read_byte(t); t->channel[n].bend = (a | read_last(t) << 7) - 8192; break;
    case 15: {
        int kind = read_byte(t), size = read_byte(t);
        if (kind == 0x51 && size == 3) {
            const u8 *p = bytes(t->at);
            t->tick_ms = (p[0] << 16 | p[1] << 8 | p[2]) / 1000.0 / t->division;
        }
        t->at += size;
        if (kind == 0x2F) {
            t->playing = false;
            return;
        }
        break;
    }
    default: t->playing = false; return;
    }
    read_delta(t);
}

/* Reverb: the hardware's own method, which runs at half the rate. These are its
 * values for the large studio, the one the game picks. Places are in samples,
 * for the left and right side. */

enum { ROOM = 0x6FE0 / 2 };
typedef struct { float at[ROOM]; int first; float back[2], last_back[2]; } Room;       /* back: what comes out of it */
static Room room, own_room;             /* the game's, and that of the bar's and the settings' own sounds */
static float wet_left, wet_right;       /* return level */

static inline float *in_room(Room *r, int at) { return &r->at[(unsigned)(r->first + at + ROOM) % ROOM]; }

static void reverb(Room *r, float left, float right)
{
    static const float comb[4] = {0x4FA8 / 32768.0f, (0xBCE0 - 0x10000) / 32768.0f, 0x4510 / 32768.0f, (0xBEF0 - 0x10000) / 32768.0f};
    static const float iir = 0x6F60 / 32768.0f, wall = (0xA680 - 0x10000) / 32768.0f, all[2] = {0x5680 / 32768.0f, 0x52C0 / 32768.0f};
    enum { X = 4 };
    static const int same[2] = {0xDFB * X, 0xB58 * X}, same_from[2] = {0xB59 * X, 0x8DA * X};
    static const int cross[2] = {0x8D9 * X, 0x5E9 * X}, cross_from[2] = {0x31D * X, 0x5EA * X};
    static const int taps[2][4] = {{0xD09 * X, 0xBD9 * X, 0x7EC * X, 0x6EF * X}, {0xA3C * X, 0x973 * X, 0x4B0 * X, 0x3D2 * X}};
    static const int all_at[2][2] = {{0x31C * X, 0x154 * X}, {0x238 * X, 0xAA * X}}, all_back[2] = {0xE3 * X, 0xA9 * X};
    const float in[2] = {-left, -right};
    for (int s = 0; s < 2; s++) {
        float old = *in_room(r, same[s] - 1);
        *in_room(r, same[s]) = (in[s] + *in_room(r, same_from[s]) * wall - old) * iir + old;
        old = *in_room(r, cross[s] - 1);
        *in_room(r, cross[s]) = (in[s] + *in_room(r, cross_from[s]) * wall - old) * iir + old;
    }
    for (int s = 0; s < 2; s++) {
        float v = 0;
        for (int k = 0; k < 4; k++)
            v += comb[k] * *in_room(r, taps[s][k]);
        for (int k = 0; k < 2; k++) {
            float old = *in_room(r, all_at[s][k] - all_back[k]);
            v -= all[k] * old;
            *in_room(r, all_at[s][k]) = v;
            v = v * all[k] + old;
        }
        r->last_back[s] = r->back[s], r->back[s] = v;
    }
    r->first = (r->first + 1) % ROOM;
}

/* Streamed music: the game refills a 16 KB buffer per channel when it is empty. */

enum { PIECE = 0x4000, QUEUE = 4 };
typedef struct { Decoder in; u8 data[QUEUE][PIECE]; int first, count, block; float left, right; u32 step; bool ended; } StreamChannel;
static StreamChannel stream[2];
static bool streaming;

/* The game's record, through its 4-byte pointers (soundstr.c, StrAttr). */
static void stream_fill(u8 *attr, int channels)
{
    for (int i = 0; i < channels; i++) {
        StreamChannel *c = &stream[i];
        u32 *buffer = (u32 *)(attr + 0x3C0 + i * 16);       /* unused, data, size, bytes filled */
        if (!buffer[3] || c->count == QUEUE)
            continue;
        memcpy(c->data[(c->first + c->count++) % QUEUE], (const void *)(uintptr_t)buffer[1], PIECE);
        buffer[3] = 0;
    }
}

static int stream_channels;
static void stream_reset(void) { streaming = false; memset(stream, 0, sizeof(stream)); }

static float stream_sample(StreamChannel *c)
{
    while (c->in.at >> 12 >= 28) {
        if (!c->count || c->ended)
            return 0;
        const u8 *in = c->data[c->first] + c->block * 16;
        c->ended = in[1] & 1;
        decode(&c->in, in);
        c->in.at -= 28 << 12;
        if (++c->block == PIECE / 16)
            c->block = 0, c->first = (c->first + 1) % QUEUE, c->count--;
    }
    float s = smooth(&c->in);
    c->in.at += c->step;
    return s;
}

/* Voice clips (adpcm.c): VAG files at a place on the disc */

static struct { Decoder in; u8 *data; size_t room; u32 size, at, step; float volume; bool on; } clip = {.volume = 1};

static u32 big(const u8 *p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

CROSS int desktop_voice(int command, int argument)
{
    u8 head[2048], *data = NULL;
    u32 size = 0, rate = 0;
    size_t room = 0;
    int status;
    if (command == 0x60) {
        disc_read(argument, 1, head);
        size = big(head + 12), rate = big(head + 16);
        if (!memcmp(head, "VAGp", 4) && size < 32 << 20) {
            u32 sectors = (size + 0x40 + 2047) / 2048;
            data = malloc(room = sectors * 2048);
            disc_read(argument, sectors, data);
        }
    }
    SDL_LockMutex(lock);
    if (command == 0x60 || command == 0x80) {
        free(clip.data);
        clip.data = data, clip.room = room, clip.on = data != NULL, clip.size = size + 0x30, clip.at = 0x40;
        clip.step = (u32)(rate * 4096.0 / 48000);
        memset(&clip.in, 0, sizeof(clip.in));
        clip.in.at = 28 << 12;
    }
    if (command == 0xB0)
        clip.volume = (argument & 0x3FFF) / 16383.0f;
    status = clip.on;
    SDL_UnlockMutex(lock);
    return status;
}

static float clip_sample(void)
{
    while (clip.in.at >> 12 >= 28) {
        if (clip.at + 16 > clip.size || clip.data[clip.at + 1] & 1) {
            clip.on = false;
            return 0;
        }
        decode(&clip.in, clip.data + clip.at);
        clip.at += 16, clip.in.at -= 28 << 12;
    }
    float s = smooth(&clip.in);
    clip.in.at += clip.step;
    return s * clip.volume;
}

/* Movies */

static short movie[1 << 18][2];         /* 5 seconds */
static unsigned movie_first, movie_count;
static bool movie_on;

void sound_movie(const short *samples, int count)
{
    SDL_LockMutex(lock);
    for (int i = 0; i < count && movie_count < SDL_arraysize(movie); i++, movie_count++)
        memcpy(movie[(movie_first + movie_count) % SDL_arraysize(movie)], samples + i * 2, 4);
    SDL_UnlockMutex(lock);
}

void sound_movie_play(bool on)
{
    SDL_LockMutex(lock);
    movie_on = on;
    if (!on)
        movie_first = movie_count = 0;
    SDL_UnlockMutex(lock);
}

/* Mixing */

static float master_left = 1, master_right = 1;
static int settings[256];               /* 0x71: stereo */
static FILE *recording;
static u32 recorded;

static float voice_sample(Voice *v)
{
    while (v->in.at >> 12 >= 28) {
        if (v->end) {
            v->on = false;
            return 0;
        }
        const u8 *in = spu + (v->wave & (SPU_SIZE - 16));
        if (in[1] & 4)
            v->loop = v->wave;
        decode(&v->in, in);
        v->wave += 16;
        if (in[1] & 1) {
            v->wave = v->loop;
            v->end = !(in[1] & 2);
        }
        v->in.at -= 28 << 12;
    }
    float s = smooth(&v->in);
    v->in.at += v->step;
    envelope(v);
    return s * v->level / 32768;
}

/* The game's own sound is this loud, without the bar's and the settings' */
static float level = 1, level_goal = 1;
/* The player's levels for each kind of sound */
enum { VOICES_PART, SOUNDS_PART, MUSIC_PART, PARTS };
static float part_level[PARTS] = {1, 1, 1}, part_goal[PARTS] = {1, 1, 1};
static bool aside;                      /* the game's sound waits */

/* What a call of mix goes on with. LIVE: the songs in the game's own form, and the bar's and the settings' sounds, which fast-forward
 * leaves at their speed. STEPPED: what keeps to the game's steps: effects, voices, and the two songs that belong to a
 * picture, the staff roll's (the one stream in use) and the movie's. */
enum { LIVE = 1, STEPPED = 2 };

/* One millisecond. Without LIVE nobody hears it. */
static void mix(short *out, int what)
{
    enum { FADE = 100 };                /* at most this fast, in ms, so that a step is not heard */
    if (what & LIVE)
        level += SDL_clamp(level_goal - level, -1.0f / FADE, 1.0f / FADE);
    for (int i = 0; what & LIVE && i < PARTS; i++)
        part_level[i] += SDL_clamp(part_goal[i] - part_level[i], -1.0f / FADE, 1.0f / FADE);
    static float dry[CHUNK][2], wet[CHUNK][2], own_wet[CHUNK][2];
    memset(dry, 0, sizeof(dry)), memset(wet, 0, sizeof(wet)), memset(own_wet, 0, sizeof(own_wet));
    for (int i = 0; what & LIVE && i < TRACKS; i++) {
        Track *t = &tracks[i];
        if (!t->playing)
            continue;
        t->wait -= 1 / t->tick_ms;
        while (t->playing && t->wait <= 0)
            event(i);
    }
    for (Voice *v = voices; v < voices + VOICES; v++) {
        if (!v->on || !(what & (v->id < 0 || v->own ? LIVE : STEPPED)))
            continue;
        update(v);
        const float part = v->own ? 1 : level;
        float (*into)[2] = v->own ? own_wet : wet;
        for (int i = 0; i < CHUNK && v->on; i++) {
            float s = voice_sample(v) * part_level[v->id < 0 ? MUSIC_PART : SOUNDS_PART];
            dry[i][0] += s * part * v->left, dry[i][1] += s * part * v->right;
            if (v->wet)
                into[i][0] += s * v->left, into[i][1] += s * v->right;
        }
    }
    for (int i = 0; i < CHUNK; i++) {
        for (int k = 0; what & STEPPED && streaming && k < stream_channels; k++) {
            float s = stream_sample(&stream[k]) * level * part_level[MUSIC_PART];
            dry[i][0] += s * stream[k].left, dry[i][1] += s * stream[k].right;
        }
        if (what & STEPPED && clip.on) {
            float s = clip_sample() * level * part_level[VOICES_PART];
            dry[i][0] += s, dry[i][1] += s;
        }
        if (i & 1 && what & LIVE) {
            if (!aside)
                reverb(&room, (wet[i][0] + wet[i - 1][0]) / 2, (wet[i][1] + wet[i - 1][1]) / 2);
            reverb(&own_room, (own_wet[i][0] + own_wet[i - 1][0]) / 2, (own_wet[i][1] + own_wet[i - 1][1]) / 2);
        }
        /* What the game's room still rings with fades too. */
        const float half_way = i & 1 ? 0.5f : 1.0f;
        float back[2];
        for (int s = 0; s < 2; s++)
            back[s] = (aside ? 0 : level * (room.last_back[s] + (room.back[s] - room.last_back[s]) * half_way)) +
                      own_room.last_back[s] + (own_room.back[s] - own_room.last_back[s]) * half_way;
        float l = (dry[i][0] + back[0] * wet_left) * master_left;
        float r = (dry[i][1] + back[1] * wet_right) * master_right;
        if (what & STEPPED && movie_on && movie_count) {  /* the game sets the volume to full. The only movie is a song */
            const short *s = movie[movie_first];
            l += s[0] * level * part_level[MUSIC_PART], r += s[1] * level * part_level[MUSIC_PART];
            movie_first = (movie_first + 1) % SDL_arraysize(movie), movie_count--;
        }
        if (!settings[0x71])
            l = r = (l + r) / 2;
        out[i * 2] = l > 32767 ? 32767 : l < -32768 ? -32768 : (short)l;
        out[i * 2 + 1] = r > 32767 ? 32767 : r < -32768 ? -32768 : (short)r;
    }
    if (recording && what & LIVE)
        recorded += fwrite(out, 4, CHUNK, recording);
}

static SoundPace pace;

static void SDLCALL supply(void *user, SDL_AudioStream *to, int more, int total)
{
    (void)user, (void)total;
    while (more > 0) {
        short out[CHUNK * 2];
        SDL_LockMutex(lock);
        if (pace == SOUND_UNHEARD)
            memset(out, 0, sizeof(out));
        else
            mix(out, pace == SOUND_FAST ? LIVE : LIVE | STEPPED);
        SDL_UnlockMutex(lock);
        SDL_PutAudioStreamData(to, out, sizeof(out));
        more -= sizeof(out);
    }
}

void sound_run(int periods)
{
    static double due;
    short out[CHUNK * 2];
    SDL_LockMutex(lock);
    for (due += periods * 1001 / 60.0; due >= 1; due -= 1)
        mix(out, pace == SOUND_FAST ? STEPPED : LIVE | STEPPED);
    SDL_UnlockMutex(lock);
}

void sound_pace(SoundPace to)
{
    SDL_LockMutex(lock);
    pace = to;
    SDL_UnlockMutex(lock);
}

static SDL_AudioStream *to;

void sound_level(float to)
{
    SDL_LockMutex(lock);
    level_goal = to;
    SDL_UnlockMutex(lock);
}

void sound_cut(void)
{
    SDL_LockMutex(lock);
    level = level_goal = 0;
    SDL_UnlockMutex(lock);
}

void sound_volume(int percent)
{
    if (to)
        SDL_SetAudioStreamGain(to, percent / 100.0f);
}

void sound_parts(int voices, int sounds, int music)
{
    SDL_LockMutex(lock);
    part_goal[VOICES_PART] = voices / 100.0f, part_goal[SOUNDS_PART] = sounds / 100.0f, part_goal[MUSIC_PART] = music / 100.0f;
    SDL_UnlockMutex(lock);
}

void sound_pause(bool on)
{
    if (to)
        on ? SDL_PauseAudioStreamDevice(to) : SDL_ResumeAudioStreamDevice(to);
}

void sound_init(bool device, const char *wav)
{
    lock = SDL_CreateMutex();
    make_bell();
    for (int i = 0; i < TRACKS; i++)
        tracks[i].bank = tracks[i].sequence = -1, tracks[i].volume = tracks[i].heard = 128;
    if (wav && (recording = fopen(wav, "wb")))
        fseek(recording, 44, SEEK_SET);
    if (device) {
        const SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, 48000};
        to = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, supply, NULL);
        if (to)
            SDL_ResumeAudioStreamDevice(to);
        else
            fprintf(stderr, "No sound: %s\n", SDL_GetError());
    }
}

void sound_close(void)
{
    if (!lock)
        return;
    SDL_LockMutex(lock);
    if (recording) {
        u32 head[11] = {0x46464952, recorded * 4 + 36, 0x45564157, 0x20746D66, 16, 1 | 2 << 16, 48000, 192000, 4 | 16 << 16, 0x61746164, recorded * 4};
        fseek(recording, 0, SEEK_SET);
        fwrite(head, 44, 1, recording);
        fclose(recording);
        recording = NULL;
    }
    SDL_UnlockMutex(lock);
}

/* The driver's calls. Targets: 3 is the synthesizer, 5 a track, 0 a sequence. */

static int free_slot(const bool *live, size_t step)
{
    for (int i = 0; i < BANKS; i++)
        if (!*(const bool *)((const char *)live + i * step))
            return i;
    return -101;
}

CROSS int func_001ABC08(int target, int a, u32 b, u32 size, u32 body, u32 body_size)
{
    int r = a;
    (void)body_size;
    SDL_LockMutex(lock);
    if (target == 3) {                  /* a new bank */
        r = free_slot(&banks[0].live, sizeof(banks[0]));
        if (r >= 0)
            banks[r] = (Bank){b, size, body, true};
    } else {                            /* give a track its bank */
        tracks[a & (TRACKS - 1)].bank = b;
    }
    SDL_UnlockMutex(lock);
    return r;
}

CROSS int func_001ABCE0(int target, int n)
{
    SDL_LockMutex(lock);
    if (target == 3) {
        for (int i = 0; i < TRACKS; i++)
            if (tracks[i].bank == n)
                silence(i, true), tracks[i].bank = -1;
        banks[n & (BANKS - 1)].live = false;
    } else {
        silence(n & (TRACKS - 1), true), tracks[n & (TRACKS - 1)].bank = -1;
    }
    SDL_UnlockMutex(lock);
    return 0;
}

static int bind(int target, int a, u32 b, u32 size)
{
    int r = a;
    SDL_LockMutex(lock);
    if (target == 0) {
        r = free_slot(&sequences[0].live, sizeof(sequences[0]));
        if (r >= 0)
            sequences[r] = (Sequence){b, size, true};
    } else {
        tracks[a & (TRACKS - 1)].sequence = b;
        tracks[a & (TRACKS - 1)].volume = 128;  /* the game fades a song to 0 and relies on this */
    }
    SDL_UnlockMutex(lock);
    return r;
}

static int unbind(int target, int n)
{
    SDL_LockMutex(lock);
    if (target == 0)
        sequences[n & (BANKS - 1)].live = false;
    else
        tracks[n & (TRACKS - 1)].sequence = -1, tracks[n & (TRACKS - 1)].playing = false;
    SDL_UnlockMutex(lock);
    return 0;
}

/* The same calls for the three kinds: songs, effect sequences and effects. */
CROSS int func_001ABF00(int target, int a, u32 b, u32 size) { return bind(target, a, b, size); }
CROSS int func_001AC1A8(int target, int a, u32 b, u32 size) { return bind(target, a, b, size); }
CROSS int func_001AC3E0(int target, int a, u32 b, u32 size) { return bind(target, a, b, size); }
CROSS int func_001ABFB0(int target, int n) { return unbind(target, n); }
CROSS int func_001AC268(int target, int n) { return unbind(target, n); }
CROSS int func_001AC490(int target, int n) { return unbind(target, n); }

/* Songs */
CROSS int func_001AC050(int track, int what, int unused, int value)
{
    Track *t = &tracks[track & (TRACKS - 1)];
    (void)unused;
    SDL_LockMutex(lock);
    switch (what) {
    case 0: start(t); break;
    case 2: case 3: t->playing = false, silence(track, false); break;
    case 0x30:
        t->volume = value * 128 / 127;
        if (t->playing)
            t->heard = t->volume;
        break;
    }
    SDL_UnlockMutex(lock);
    return 0;
}
CROSS int func_001AC108(int track) { return tracks[track & (TRACKS - 1)].playing; }

/* Effects: note on (0x11) and off (0x13). Arguments: track, call, id, unused,
 * program, unused, key, volume and pan. */
CROSS void desktop_sound_note(const int *a)
{
    SDL_LockMutex(lock);
    if (a[1] == 0x11)
        note_on(a[0] & (TRACKS - 1), 0, a[2] & 255, a[4], a[6], a[7] & 127, a[8]);
    else
        note_off(a[0] & (TRACKS - 1), 0, a[2] & 255, a[6]);
    SDL_UnlockMutex(lock);
}
CROSS int func_001AC310(void) { return 0; }     /* effect sequences: only a demonstration on the disc */

CROSS int func_001ABA98(int target, int what, int a, int b)
{
    SDL_LockMutex(lock);
    if (target == 3 && what == 0x80)
        master_left = a / 127.0f, master_right = b / 127.0f;
    if (target == 3 && what == 0x84)
        wet_left = a / 127.0f, wet_right = b / 127.0f;
    SDL_UnlockMutex(lock);
    return 0;
}

CROSS int func_001ABD88(int target, int what, int value)
{
    SDL_LockMutex(lock);
    if (what == 0x71)
        settings[0x71] = value;
    else if (what == 0x1F)              /* a track's notes end */
        silence(target & (TRACKS - 1), true);
    SDL_UnlockMutex(lock);
    return 0;
}
CROSS int func_001ABE48(int target, int what) { (void)target; return settings[what & 255]; }

/* The effect record the game reads, changes and writes back (sceSdEffectAttr). */
static u32 effect[2][5];
CROSS int sceSdRemote(int wait, int call, int core, u32 *attr)
{
    (void)wait;
    if (call == 0x8140)
        memcpy(attr, effect[core & 1], sizeof(effect[0]));
    if (call == 0x8130) {
        memcpy(effect[core & 1], attr, sizeof(effect[0]));
        SDL_LockMutex(lock);
        wet_left = (short)attr[2] / 32768.0f, wet_right = (short)(attr[2] >> 16) / 32768.0f;
        SDL_UnlockMutex(lock);
    }
    return 0;
}

/* Streams */
CROSS int func_001ACE68(int track, int what, u8 *attr, int mode)
{
    (void)track;
    if (what == 0xE0)
        return 0;
    SDL_LockMutex(lock);
    switch (what) {
    case 0xE1:                          /* open: bit 0 left, bit 1 right */
        stream_reset();
        stream_channels = mode == 3 ? 2 : 1;
        break;
    case 0xE5:
        for (int i = 0; i < stream_channels; i++) {
            const u16 *c = (const u16 *)(attr + 0x20 + i * 0x74);
            stream[i].left = c[4] / 16384.0f, stream[i].right = c[5] / 16384.0f, stream[i].step = c[6];
            stream[i].in.at = 28 << 12;
        }
        stream_fill(attr, stream_channels);
        streaming = true;
        break;
    case 0xEC: case 0xED: stream_fill(attr, stream_channels); break;
    case 0xEF: case 0xE2: stream_reset(); break;
    }
    SDL_UnlockMutex(lock);
    return 0;
}

#define NOTHING(name) CROSS int name(void) { return 0; }
NOTHING(func_001ABA60) NOTHING(func_001ABA68) NOTHING(func_001AC638) NOTHING(func_001AC6E8) NOTHING(func_001AD440) NOTHING(func_001AD4A8)

/* The settings screen: the game's sound stops where it is, and only the screen's own is heard. */
void sound_aside(bool on)
{
    static Voice kept_voices[VOICES];
    static bool playing[TRACKS], was_streaming, was_clip, was_movie;
    SDL_LockMutex(lock);
    if (on && !aside) {
        memcpy(kept_voices, voices, sizeof(voices));
        for (int i = 0; i < VOICES; i++)
            voices[i].on &= voices[i].own, kept_voices[i].on &= !kept_voices[i].own;
        for (int i = 0; i < TRACKS; i++)
            playing[i] = tracks[i].playing, tracks[i].playing = false;
        was_streaming = streaming, was_clip = clip.on, was_movie = movie_on;
        streaming = clip.on = movie_on = false;
    } else if (!on && aside) {
        for (int i = 0, k = 0; i < VOICES; i++) {       /* the screen's last sound rings on */
            if (!voices[i].on)
                continue;
            while (k < VOICES && kept_voices[k].on)
                k++;
            if (k < VOICES)
                kept_voices[k] = voices[i];
        }
        memcpy(voices, kept_voices, sizeof(voices));
        for (int i = 0; i < TRACKS; i++)
            tracks[i].playing = playing[i];
        streaming = was_streaming, clip.on = was_clip, movie_on = was_movie;
    }
    aside = on;
    SDL_UnlockMutex(lock);
}

void sound_effect(int track, int number, int volume, int pan)
{
    SDL_LockMutex(lock);
    note_on(track & (TRACKS - 1), 0, OWN, number >> 7 & 1, number & 127, volume & 127, pan);
    SDL_UnlockMutex(lock);
}

void sound_keep(Keep *k)
{
    SDL_LockMutex(lock);
    KEEP(k, iop), KEEP(k, spu), KEEP(k, used), KEEP(k, used_count), KEEP(k, banks), KEEP(k, voices), KEEP(k, tracks), KEEP(k, sequences);
    KEEP(k, room), KEEP(k, wet_left), KEEP(k, wet_right), KEEP(k, stream), KEEP(k, streaming), KEEP(k, stream_channels);
    KEEP(k, movie), KEEP(k, movie_first), KEEP(k, movie_count), KEEP(k, movie_on);
    KEEP(k, master_left), KEEP(k, master_right), KEEP(k, settings), KEEP(k, effect);
    u8 *data = clip.data;
    size_t have = clip.room;
    KEEP(k, clip);
    clip.data = data, clip.room = have;
    keep_block(k, (void **)&clip.data, clip.data ? clip.size : 0, &clip.room);
    SDL_UnlockMutex(lock);
}
