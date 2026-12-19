/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

/* Per-frame update of a camera control driven by a RaceInput pad (the case-2
 * mode of func_003FAC90). Reads the pad's port, newly pressed buttons, button
 * state and direction bits, and keeps the held and pressed words. The held
 * buttons 0x1/0x200/0x2/0x400 pick a sub-mode: with none held, a vertical
 * direction is stored as the pitch step, otherwise the 0x1/0x2 button axis is
 * stored as the turn step together with the four stick values (left and right
 * Y negated), and when all sticks are centred the first of the pressed buttons
 * 0x40/0x20/0x2000/0x10 raises its request flag. With exactly one of the
 * selector buttons held the horizontal direction goes to that sub-mode's slot
 * and the mode byte is set to 1..4; in mode 1 a centred direction with 0x10
 * pressed raises one more request. Other button combinations change nothing. */

struct RaceInput {
    char pad0[0x178];
    float stickLX;
    float stickLY;
    float stickRX;
    float stickRY;
    char pad188[0x1C4 - 0x188];
    s32 port;
};

extern "C" s32 func_00426A90(RaceInput *);
extern "C" s32 RaceInput__getButtons(RaceInput *);
extern "C" s32 func_00426A88(RaceInput *);
extern "C" s32 func_00426A68(RaceInput *);

struct CameraControl {
    RaceInput *controller;
    RaceInput *input;
    RaceInput *inputAlt;
    s32 held;
    s32 pressed;
    s32 port;
    char pad18[0x3C - 0x18];
    float lx, ly, rx, ry;
    s8 turn;
    s8 pitch;
    s8 dir[4];
    bool req52 : 8;
    bool req53 : 8;
    bool req54 : 8;
    bool req55 : 8;
    bool req56 : 8;
    u8 mode;
};

extern "C" void func_003FAD78(CameraControl *c)
{
    RaceInput *in = c->input;
    c->port = in->port;
    s32 pressed = func_00426A90(in);
    s32 buttons = RaceInput__getButtons(in);
    s32 held = func_00426A88(in);
    s32 dpad = func_00426A68(in);
    c->held = held;
    c->pressed = pressed;

    float lx = in->stickLX;
    float ly = -in->stickLY;
    float rx = in->stickRX;
    float ry = -in->stickRY;

    int x = 0;
    int y = 0;
    if (dpad & 4) y--;
    if (dpad & 8) y++;
    if (dpad & 2) x--;
    if (dpad & 1) x++;

    int a = 0;
    if (buttons & 2) a--;
    if (buttons & 1) a++;

    int shift = 0;
    if (held & 1) shift |= 1;
    if (held & 0x200) shift |= 2;
    if (held & 0x2) shift |= 4;
    if (held & 0x400) shift |= 8;

    switch (shift) {
    case 0:
        if (y != 0) {
            c->pitch = y;
            break;
        }
        c->turn = a;
        c->mode = 0;
        c->lx = lx;
        c->ly = ly;
        c->rx = rx;
        c->ry = ry;
        if (lx == 0.0f && ly == 0.0f && rx == 0.0f && ry == 0.0f) {
            if (pressed & 0x40)
                c->req52 = true;
            else if (pressed & 0x20)
                c->req53 = true;
            else if (pressed & 0x2000)
                c->req54 = true;
            else if (pressed & 0x10)
                c->req55 = true;
        }
        break;
    case 1:
        c->dir[0] = x;
        c->mode = 1;
        if (x == 0 && (pressed & 0x10))
            c->req56 = true;
        break;
    case 2:
        c->dir[1] = x;
        c->mode = 2;
        break;
    case 4:
        c->dir[2] = x;
        c->mode = 3;
        break;
    case 8:
        c->dir[3] = x;
        c->mode = 4;
        break;
    }
}
