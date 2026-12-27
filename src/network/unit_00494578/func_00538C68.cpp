#include "network_memory.h"

extern "C" void free(void *block);

extern "C" int func_00538C68(void **block) {
    void *p = *block;
    if (p != 0) {
        void (*release)(void *) = D_0064B71C;
        if (release == 0) {
            free(p);
        } else {
            release(p);
        }
        *block = 0;
    }
    return 0;
}
