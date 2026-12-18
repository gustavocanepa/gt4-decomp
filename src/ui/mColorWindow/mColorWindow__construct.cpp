#include "types.h"

struct Vec4 {
    char pad[0x10];
};

struct mComposite;

struct Sub {
    char pad0[4];
    s32 f4;
    s32 f8;
    s32 fC;
};

struct mColorWindow {
    char pad0[4];
    s32 vtbl;
    char pad8[0xA8];
    Sub sub;
    s32 fC0;
    char fC4[4];
};

extern "C" void func_00105250(char *arg0);
extern "C" void func_002030A0(Vec4 *arg0);
extern "C" void ui__destroyAndDeleteIfOwned(int arg0, int arg1);
extern "C" void *mComposite__construct(struct mComposite *arg0);
extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" s32 func_005E4EA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern "C" void *MColor__tf(void);

extern char mColorWindow__vtable[];

extern "C" void mColorWindow__construct(struct mColorWindow *self) {
    Sub *s;
    s32 spare[4];
    s32 sp[4];
    Vec4 v;

    mComposite__construct((struct mComposite *)self);
    s = &self->sub;
    self->vtbl = (s32)mColorWindow__vtable;
    s->f4 = 0;
    s->f8 = 0;
    s->fC = 0;
    s32 p = (s32)adhoc__allocateAligned(0x10, 4, *(const char **)MColor__tf());
    s->fC = p + 0x10;
    s->f4 = p;
    s->f8 = p;
    sp[0] = p;
    func_002030A0(&v);
    s->f8 = func_005E4EA8(sp[0], 1, (s32)&v, 0);
    ui__destroyAndDeleteIfOwned((int)&v, 2);
    self->fC0 = 0;
    func_00105250(self->fC4);
}
