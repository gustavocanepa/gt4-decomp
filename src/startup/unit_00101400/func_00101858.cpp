/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

typedef int s32;

extern Thread *D_00617D80;
extern volatile s32 D_00617D84;
extern char D_006D67E0[];

extern "C" void func_001016E8(void *);
extern "C" void func_00100B60(void);
extern "C" void func_00100C38(s32);
extern "C" void func_00100C60(float, float, float);

extern "C" void func_00101858(void) {
    D_00617D84 = 0;
    Thread *r = func_00578968(ThreadDescriptor(func_001016E8, 0), StackDescriptor(D_006D67E0, 0x8000).encoded(),
                              func_00578610(func_00578B50(4, 0)));
    D_00617D80 = r;
    func_005788B8(r);
    func_00100B60();
    func_00100C60(0.0f, 0.0f, 0.0f);
    func_00100C38(2);
}
