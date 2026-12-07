/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;

struct Config { s8 first; s8 keys[12]; s8 ids[16]; s8 last; };
struct Setup { char pad[0x10]; struct Config cfg; };
struct Bits { char data[0x30]; };
struct Packet { u16 a; u16 type; u16 b; u16 count; };
struct State { u8 flags; u8 mode; s16 pad2; s16 s4; s16 pad6; s16 s8_; s16 sA; s16 sC; s16 sE; };
struct Self { struct State *state; };

extern "C" void *func_0055F1F0(void *);
extern "C" void func_0055F198(void *, void *);
extern "C" int func_0055EFC8(void *, int);
extern "C" void func_0055F150(void *, int, int);
extern "C" void func_004389F8(void *, void *, const s8 *, const u8 *, int);
extern "C" short func_0055EF50(void *, int);
extern "C" void func_004386F0(void *, int, int, int);
extern u8 D_006A64C0[];
extern u8 D_006A64D0[];
extern u8 D_006A64E0[];
extern s16 D_00622F58[];
extern u16 D_00623158[];

static inline int min_(int a, int b) { return a < b ? a : b; }
/* Doubles a raw 0-255 axis value, then expresses it as a percentage of d; both steps saturate at 256. */
static inline int percent(int v, int d)
{
    int x = v << 1;
    if (x >= 256)
        x = 256;
    int q = x * 100 / d;
    if (q >= 256)
        q = 256;
    return q;
}

extern "C" void func_0043BBC0(struct Setup *setup, struct Self *self, struct Packet *packet, int mode)
{
    struct Config cfg = setup->cfg;
    struct Bits bits;
    struct State *state = self->state;
    char *r = (char *)packet + 4;
    int type = packet->type;
    int flag = ((type >> 4) & 0xF) == 5;
    int i, count;

    func_0055F198(&bits, func_0055F1F0(packet));
    if (mode == 2) {
        cfg.ids[0] = -1;
        cfg.ids[1] = -1;
        cfg.ids[2] = -1;
        cfg.ids[3] = -1;
    }
    if (func_0055EFC8(&bits, 0x17) || func_0055EFC8(&bits, 0x15)) {
        func_0055F150(&bits, 0x14, 0);
        func_0055F150(&bits, 0x16, 0);
    }
    func_004389F8(self, &bits, cfg.ids, D_006A64D0, 0x10);

    if (flag) {
        int a = percent((u8)func_0055EF50(r, 5), 60);
        int b = percent((u8)func_0055EF50(r, 4), 60);
        if (a == 0 && b == 0) {
            state->mode = 0;
            state->s4 = 0;
            state->flags &= ~1;
        } else {
            state->mode = 3;
            state->flags |= 1;
            state->s4 = (a - b) << 4;
        }
    }

    count = *(u16 *)(r + 2);
    if (count > 12)
        count = 12;
    for (int j = 0; j < count; j++) {
        int v = func_0055EF50(r, D_006A64C0[j]);
        int k = cfg.keys[j];
        if (k == 0) {
            if (state->s4 != 0)
                continue;
            v = D_00622F58[v];
        } else {
            v = D_00623158[v];
        }
        func_004386F0(self, 2, k, v);
    }

    if (flag) {
        for (i = 0; i < 12; i++) {
            int v = func_0055EF50(r, D_006A64E0[i]);
            int k = cfg.ids[i];
            if (v == 0)
                continue;
            switch (k) {
            case -1:
                break;
            case 4:
                state->flags |= 2;
                state->s8_ = percent((u8)v, 35) << 4;
                break;
            case 5:
                state->flags |= 4;
                state->sA = percent((u8)v, 65) << 4;
                break;
            case 6:
                state->flags |= 16;
                state->sE = percent((u8)v, 20) << 4;
                break;
            case 7:
                state->flags |= 8;
                state->sC = percent((u8)v, 35) << 4;
                break;
            case 17:
                break;
            }
        }
    }
}
