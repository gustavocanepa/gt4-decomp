/* compiler: ee-gcc2.96-as2004g */
#include "sync_entry.h"
static inline int allocate(unsigned int n) {
        for (int i = 0; i < (int)(SYNC_ENTRY_COUNT - n); i++) {
            if (D_0064B4B4->states[i] == 0) {
                int end = i + n;
                int ok = 1;
                for (int j = i + 1; j < end; j++) {
                    if (D_0064B4B4->states[j] != 0) { ok = 0; break; }
                }
                if (ok) {
                    for (int j = i; j < end; j++) D_0064B4B4->states[j] = 1;
                    return i;
                }
            }
        }
    return -1;
}
extern "C" int func_0051AF08(unsigned int n) {
    if (n >= (unsigned int)SYNC_ENTRY_COUNT) return 0x100;
    return allocate(n);
}
