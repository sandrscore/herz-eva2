/* Interactive standalone input check. No guest image or runtime required. */
#include "input.h"
#include "tasks.h"
#include "menu.h"
#include <stdio.h>

extern CROSS int func_0015C5D0(void);
extern CROSS void func_00106330(int mode);

static int ready;
static CROSS void connect_pad(void) { ready = func_0015C5D0(); }

static const Uint32 ink = 0xe4eceb, muted = 0x98adbb, green = 0x7cf5bf, orange = 0xffb16c;

static void color(SDL_Renderer *r, Uint32 rgb)
{
    SDL_SetRenderDrawColor(r, rgb >> 16, rgb >> 8, rgb, 255);
}

static void box(SDL_Renderer *r, int x, int y, int w, int h, Uint32 rgb)
{
    color(r, rgb);
    SDL_RenderFillRect(r, &(SDL_FRect){x, y, w, h});
}

static void label(SDL_Renderer *r, int x, int y, Uint32 rgb, const char *str)
{
    color(r, rgb);
    SDL_RenderDebugText(r, x, y, str);
}

static void stick(SDL_Renderer *r, int x, const PadStick *s, const char *name)
{
    const int y = 152;
    label(r, x, y - 18, muted, name);
    box(r, x, y, 98, 98, 0x0b141d);
    box(r, x + 34, y + 34, 30, 30, 0x19303a);
    box(r, x + 49, y, 1, 98, 0x32505b);
    box(r, x, y + 49, 98, 1, 0x32505b);
    box(r, x + 1 + s->x * 90 / 255, y + 1 + s->y * 90 / 255, 7, 7, green);
    color(r, ink);
    SDL_RenderDebugTextFormat(r, x, y + 10 + 98, "X %3d  Y %3d", s->x, s->y);
    SDL_RenderDebugTextFormat(r, x, y + 24 + 98, "STEP %+d / %+d", s->ax, s->ay);
}

static void draw(SDL_Renderer *r, int port)
{
    static const char *names[] = {
        "L2", "R2", "L1", "R1", "TRI", "CIRCLE", "CROSS", "SQUARE",
        "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT"
    };
    const PadState *p = &D_00215BC0[port];
    const char *name = desktop_gamepad_name(port);
    color(r, 0x0e1822);
    SDL_RenderClear(r);
    box(r, 20, 19, 4, 12, orange);
    label(r, 32, 21, ink, "EVA2  /  DESKTOP INPUT");
    label(r, 284, 21, muted, "F1 / F2  PORT    F3  STICKS");
    label(r, 509, 21, orange, "ESC");
    box(r, 20, 47, 516, 63, 0x192936);
    color(r, green);
    SDL_RenderDebugTextFormat(r, 32, 59, "PORT %02d   %.48s", port + 1,
                              name ? name : port ? "DISCONNECTED" : "KEYBOARD");
    color(r, ink);
    SDL_RenderDebugTextFormat(r, 32, 83, "HELD %04X    PRESS %04X    RELEASE %04X    REPEAT %04X",
                              p->held, p->trig, p->rel, p->rep);
    if (desktop_menu_row() < 0) {
        const char *mode = (p->cfg & 9) == 9 ? "BOTH" : p->cfg & 1 ? "LEFT" : p->cfg & 8 ? "RIGHT" : "OFF";
        color(r, muted);
        SDL_RenderDebugTextFormat(r, 385, 134, "STICK D-PAD %s", mode);
    }
    stick(r, 20, &p->l, "LEFT STICK");
    stick(r, 138, &p->r, "RIGHT STICK");
    label(r, 260, 134, muted, "BUTTONS");
    for (int i = 0; i < 16; i++) {
        int x = 260 + (i % 4) * 70, y = 152 + (i / 4) * 34;
        bool down = p->held & (1u << i);
        box(r, x, y, 65, 29, down ? green : 0x1c2e3c);
        label(r, x + 32 - 4 * (int)SDL_strlen(names[i]), y + 11, down ? 0x0e1822 : ink, names[i]);
    }
    box(r, 20, 302, 516, 1, 0x32505b);
    label(r, 20, 317, muted, "WASD  STICK    ARROWS  D-PAD    ENTER  CIRCLE    BKSP  CROSS");
    label(r, 20, 334, muted, "I / J  TRI / SQUARE     SPACE  START     TAB  SELECT");
    int row = desktop_menu_row();
    if (row >= 0) {
        box(r, 246, 119, 297, 178, 0x0e1822);
        label(r, 260, 130, orange, "USE AS D-PAD  /  PORT 01 INPUT");
        for (int i = 0; i < 4; i++) {
            box(r, 260, 148 + i * 30, 275, 26, i == row ? green : 0x1c2e3c);
            label(r, 271, 157 + i * 30, i == row ? 0x0e1822 : ink, desktop_menu_label(i));
        }
        label(r, 260, 277, muted, "ENTER  APPLY    BACKSPACE  CANCEL");
    }
    SDL_RenderPresent(r);
}

int main(int argc, char **argv)
{
    bool smoke = argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0;
    SDL_Window *window = NULL;
    SDL_Renderer *r = NULL;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD) ||
        !SDL_CreateWindowAndRenderer("EVA2 | Desktop input", 1112, 720, SDL_WINDOW_RESIZABLE, &window, &r) ||
        !SDL_SetRenderLogicalPresentation(r, 556, 360, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        fprintf(stderr, "%s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    desktop_tasks_init();
    desktop_input_init(true);
    func_00106330(1);
    hhTaskMake(connect_pad, 0);
    Uint64 next = SDL_GetTicksNS();
    int port = 0, frames = 0;
    bool running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            desktop_input_event(&e);
            if (e.type == SDL_EVENT_QUIT)
                running = false;
            if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_START) {
                port = 0;
                desktop_menu_open();
            }
            if (e.type == SDL_EVENT_KEY_DOWN) {
                if (e.key.scancode == SDL_SCANCODE_ESCAPE) running = false;
                if (e.key.scancode == SDL_SCANCODE_F1) port = 0;
                if (e.key.scancode == SDL_SCANCODE_F2) port = 1;
                if (e.key.scancode == SDL_SCANCODE_F3 && !e.key.repeat) {
                    port = 0;
                    desktop_menu_open();
                }
            }
        }
        Uint64 now = SDL_GetTicksNS();
        if (now < next) {
            SDL_DelayNS(next - now);
            continue;
        }
        /* Bound catch-up after a window drag or suspended process. */
        if (now - next > 100000000)
            next = now;
        while (next <= now) {
            desktop_input_step();
            func_00137250();
            next += 1000000000 / 60;
        }
        if (smoke && frames == 3)
            desktop_menu_open();
        draw(r, port);
        if (smoke && ++frames == 6)
            break;
    }
    desktop_input_close();
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(window);
    desktop_tasks_shutdown();
    SDL_Quit();
    return smoke && (!ready || D_00215BC0[0].id != 7 || desktop_menu_row() != 1);
}
