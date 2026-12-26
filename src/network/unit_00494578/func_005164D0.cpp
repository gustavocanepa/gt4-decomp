#include "sync_entry.h"
extern "C" int func_00516130(int) throw();

extern "C" int func_005164D0(void) {
    int i;
    for (i = 0; i < SYNC_ENTRY_COUNT; i++) {
        if (D_00854038.states[i] == SYNC_ENTRY_ACTIVE) {
            func_00516130(i);
        }
        D_00854038.states[i] = 0;
    }
    return 0;
}
