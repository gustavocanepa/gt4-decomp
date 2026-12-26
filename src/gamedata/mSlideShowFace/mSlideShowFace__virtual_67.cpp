/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

typedef int s32;
struct Obj {
    char pad0[0xA0];
    Thread *fA0;
    s32 fA4, fA8, fAC;
    s32 bufs[2];
    s32 fB8;
    char media_stream[0x1DE0];  /* 0xBC..0x1E9B */
    char media_decoder[0xB4];   /* 0x1E9C..0x1F4F */
    s32 unk1F50;
};
extern "C" void mTextFace__virtual_67(void *);
extern "C" void func_001AAF80(void *);
extern "C" s32 malloc(s32) throw();
extern "C" void func_001C6E00(void *, void *, s32, s32);
extern "C" void func_001C7298(void *);
extern "C" void func_001AAA20(void *);
extern "C" void mSlideShowFace__virtual_67(Obj *self) {
    mTextFace__virtual_67(self);
    self->fA8 = 0;
    self->fAC = 1;
    self->fA4 = 0;
    func_001AAF80(self);
    Thread *r = func_00575098(ThreadDescriptor(func_001AAA20, self), 0);
    self->fA0 = r;
    func_005788B8(r);
    for (s32 k = 0; k < 2; k++) {
        self->bufs[k] = malloc(0x384000);
    }
    s32 m = malloc(0x80000);
    self->fB8 = m;
    func_001C6E00(self->media_stream, self->bufs, m, 0x80000);
    func_001C7298(self->media_decoder);
}
