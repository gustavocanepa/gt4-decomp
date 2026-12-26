/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

struct Obj { char pad[0x5C]; Thread *f5C; Thread *f60; char pad64[0xDC-0x64]; int fDC; int *fE0; };
extern char D_008700C0[];
extern char D_008710C0[];
extern char D_0064CCC0[];
extern "C" void func_00553B80(void *);
extern "C" void func_00553C08(void *);
extern "C" void func_00554180(void *);
extern "C" void func_005537C8(Obj *o) {
    o->fDC = 0;
    o->fE0 = &o->fDC;
    o->f60 = func_00578968(ThreadDescriptor(func_00553B80, o), StackDescriptor(D_008700C0, 0x1000).encoded(),
                           func_00578610(func_00578B50(3, -1)));
    func_005788B8(o->f60);
    o->f5C = func_00578968(ThreadDescriptor(func_00553C08, o), StackDescriptor(D_008710C0, 0x1000).encoded(),
                           func_00578610(func_00578B50(3, 1)));
    func_005788B8(o->f5C);
    func_00554180(D_0064CCC0);
}
