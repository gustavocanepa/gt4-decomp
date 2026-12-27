/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "network_memory.h"
typedef int s32;


extern "C" s32 *func_00522098(void) {
    s32 *p = 0;

    func_00538BF8((void **)&p, 0x20);
    if (p != 0) {
        *p = 1;
        return p;
    }
    return 0;
}
