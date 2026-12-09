/* compiler: ee-gcc2.96-no-strict-aliasing */
/* DevelopCamera::virtual_21 (CameraSys::CameraManager): per-frame update. For each window it checks whether the
 * tracked car and its kind are unchanged against the history at +0xACC, whether the window's object is visible
 * (byte +0x16B), and steps the window state from func_003744F0 through a switch (resetting f18C..f198 when
 * needed); the flag bytes at +0xAC8 and +0xC20 are updated with 64-bit read-modify-writes. The state is bound to a
 * const reference parameter of state_changed() so it gets the original's stack slot. */
typedef int s32;
typedef float f32;
typedef unsigned long long u64;

struct Obj { char *vt; };
struct ObjEnt { short delta, index; Obj *(*fn)(void *, int); };
struct IntEnt { short delta, index; int (*fn)(void *, int); };
struct FltEnt { short delta, index; f32 (*fn)(void *); };

struct Out { s32 a; s32 b; f32 c; f32 d; };

struct Control { char pad[0x14]; s32 kind; char pad18[0x40]; };

struct Window {
    char target[0xD0];      /* 0x000 */
    Control control;        /* 0x0D0 */
    s32 state;              /* 0x128 */
    char pad12C[0x20];
    Obj *f14C;              /* 0x14C */
    char pad150[0x3C];
    s32 f18C;
    s32 f190;
    s32 f194;
    s32 f198;
};

struct History {
    s32 count;
    s32 last;
    s32 a[6];
    s32 b[6];
};

struct InfoB0 { char pad[0x34]; s32 count; f32 *list; };
struct Info4 { char pad[0xB0]; InfoB0 *pB0; };
struct Info80 { char pad[4]; Info4 *p4; };
struct Car { char pad[0x80]; Info80 *p80; char pad84[0x38]; s32 fBC; char padC0[0x1C]; s32 fDC; };

struct CameraManager {
    char *vt;
    s32 random;             /* 0x004 */
    s32 displayEnable;      /* 0x008 */
    s32 replayMode;         /* 0x00C */
    Window win[6];          /* 0x010 */
    s32 windowMax;          /* 0x9B8 */
    s32 current;            /* 0x9BC */
    char f9C0[0x100];
    f32 fAC0;
    f32 fAC4;
    s32 fAC8;
    History hist;           /* 0xACC */
    char pad[0xB80 - 0xB04];
    char fB80[0x9C];
    s32 start;              /* 0xC1C */
    u64 fC20;
    s32 fC28;
    s32 fC2C;
};

extern "C" f32 func_00578598(s32 *);
extern "C" void func_00400A18(void *);
extern "C" void func_003744D8(Out *);
extern "C" void func_003FAD18(void *);
extern "C" void func_003FAC90(void *, s32);
extern "C" void func_003FAD38(void *);
extern "C" void func_003FBC58(void *);
extern "C" s32 func_003744F0(CameraManager *, Car *, s32, s32, s32);
extern "C" void func_003747B8(CameraManager *, Car *, s32, s32, s32);
extern "C" s32 func_0036EC60(s32);
extern "C" f32 func_003FC5F8(Window *);
extern "C" void func_00374E90(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_003751F0(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_003754F0(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_003756D8(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_00375860(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_00375980(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_00375B80(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_00375D20(CameraManager *, Car *, s32, s32, s32, Out *);
extern "C" void func_00376AF0(CameraManager *, Car *, s32, s32, s32, Out *);

static inline s32 mode_of(CameraManager *self, s32 i)
{
    IntEnt *e = (IntEnt *)(self->vt + 0x150);
    return e->fn((char *)self + e->delta, i);
}

static inline Obj *obj_of(CameraManager *self, s32 i)
{
    ObjEnt *e = (ObjEnt *)(self->vt + 0xD8);
    return e->fn((char *)self + e->delta, i);
}

static inline f32 obj_f(Obj *o)
{
    FltEnt *e = (FltEnt *)(o->vt + 0xD0);
    return e->fn((char *)o + e->delta);
}

static inline void set_state(Window *w, const s32 &s) { w->state = s; }
static inline bool state_changed(Window *w, const s32 &s) { return s != w->state; }
extern "C" void DevelopCamera__virtual_21(CameraManager *self, Car *car, s32 arg2, s32 arg3)
{
#define AC8 (*(u64 *)&self->fAC8)
    s32 i;

    self->fAC0 = 0;
    self->fAC4 = 0;
    AC8 &= ~0xFFull;
    AC8 &= ~0xFF00ull;
    func_00578598(&self->random);
    func_00400A18(self->fB80);
    for (i = 0; i < self->windowMax; i++) {
        Out out;
        History *h = &self->hist;
        Window *w = &self->win[i];
        Control *ctrl = &w->control;
        s32 restart = 0;
        s32 kind;
        s32 same;
        f32 f;

        func_003744D8(&out);
        if (car->fDC != 0)
            func_003FAD18(ctrl);
        else
            func_003FAC90(ctrl, mode_of(self, i) == 7 ? 2 : 0);
        if (arg3 == 0)
            func_003FAD38(ctrl);
        func_003FBC58(w);
        kind = ctrl->kind;
        if (kind == 1 && mode_of(self, i) != 7)
            func_003FAD18(ctrl);
        same = 1;
        if (car->fBC > h->last)
            same = 0;
        if (kind != h->a[i])
            same = 0;
        s32 st = func_003744F0(self, car, i, kind, same);
        if (state_changed(w, st) || !same) {
            restart = 1;
            func_003FAD18(ctrl);
            func_003747B8(self, car, arg2, st, i);
        }
        w->state = st;
        if (kind == 1 && mode_of(self, i) != 7)
            func_003FAD18(ctrl);
        switch (mode_of(self, i)) {
        case 0: func_00374E90(self, car, arg2, i, restart, &out); break;
        case 1: func_003751F0(self, car, arg2, i, restart, &out); break;
        case 2: func_003754F0(self, car, arg2, i, restart, &out); break;
        case 4: func_003756D8(self, car, arg2, i, restart, &out); break;
        case 3: func_00375860(self, car, arg2, i, restart, &out); break;
        case 5: func_00375980(self, car, arg2, i, restart, &out); break;
        case 6: func_00375B80(self, car, arg2, i, restart, &out); break;
        case 7: func_00375D20(self, car, arg2, i, restart, &out); break;
        case 8: func_00376AF0(self, car, arg2, i, restart, &out); break;
        }
        h->a[i] = kind;
        w->f198 = 0;
        w->f18C = -1;
        w->f190 = -1;
        w->f194 = -1;
        f = out.c;
        if (f == 0.0f)
            f = obj_f(obj_of(self, i));
        if (f > 0.0f) {
            self->fAC0 = f;
            AC8 = (AC8 & ~0xFFull) | 1;
        }
        {
            s32 one = 1;
            s32 vis = out.a != 0;
            vis = *((unsigned char *)obj_of(self, i) + 0x16B) ? vis : one;
            self->hist.b[i] = vis;
        }
        f = out.d;
        if (f > 0.0f) {
            self->fAC4 = f;
            AC8 = (AC8 & ~0xFF00ull) | 0x100;
        }
    }
    {
        History *h = &self->hist;
        h->count = func_0036EC60(h->count);
        h->last = car->fBC;
    }
    self->fC2C = func_0036EC60(self->fC2C);
    self->fC20 &= ~0xFF00ull;
    if (*(unsigned char *)&self->fC20 == 0) {
        Window *w = &self->win[0];
        if (obj_of(self, 0) == w->f14C) {
            f32 hi = *(f32 *)((char *)w + 0x34);
            f32 lo = func_003FC5F8(w);
            InfoB0 *info = car->p80->p4->pB0;
            s32 n = info->count;
            s32 j;
            for (j = 0; j < n; j++) {
                f32 x = info->list[j];
                if (lo <= x && x <= hi) {
                    self->fC20 = (self->fC20 & ~0xFF00ull) | 0x100;
                    if (j == self->start)
                        self->fC20 = (self->fC20 & ~0xFFull) | 1;
                }
            }
        }
    }
}
