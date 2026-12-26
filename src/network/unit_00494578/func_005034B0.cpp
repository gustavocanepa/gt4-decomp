/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

typedef int s32;
typedef unsigned int u32;
struct Obj { char pad0[0x38]; Thread *unk38; char pad3C[0x2180 - 0x3C]; s32 unk2180; s32 unk2184; s32 unk2188; };
extern char D_00851480[];
extern "C" void func_00503780(void *);
extern "C" void func_00503688(void);
extern "C" s32 func_005782E8(s32, s32);
extern "C" s32 func_005AD990(s32, void *, s32, Obj *);

extern "C" void func_005034B0(Obj *arg0) {
    arg0->unk2180 = func_005782E8(0, 0xFF);
    arg0->unk2188 = 0;
    Thread *r = func_00578968(ThreadDescriptor(func_00503780, arg0), StackDescriptor(D_00851480, 0x2000).encoded(),
                              func_00578610(func_00578B50(4, 1)));
    arg0->unk38 = r;
    func_005788B8(r);
    arg0->unk2184 = func_005AD990(2, (void *)func_00503688, 0, arg0);
}
