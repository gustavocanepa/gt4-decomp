/* compiler: ee-gcc2.96-nsa-as2004 */
#include "libstream/thread.h"

extern "C" char D_008722C0[];
extern "C" void func_00557AD0(void *);

extern "C" void func_005579F0(void *context)
{
    StackDescriptor stack(D_008722C0, 0x1000);
    Thread *slot = func_005750C0(stack.encoded(), func_00578610(func_00578B50(3, 0)));
    slot->callback = ThreadCallback(func_00557AD0, context);
    func_005788B8(slot);
}
