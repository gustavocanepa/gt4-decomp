#include "types.h"
#include "sync_entry.h"
#include "player_range.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void func_0051B9F0(void *);                         /* extern */
void *func_00535A18(u32);                             /* extern */

extern PlayerRange **D_00863770;

void func_0051BA60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u32 temp_a0;
    u32 var_s0;
    SyncState *temp_v0;

    if (D_00863770 != 0) {
        var_s0 = 0;
        do {
            temp_a0 = var_s0;
            var_s0 += 1;
            func_0051B9F0(func_00535A18(temp_a0));
        } while (var_s0 < 4U);
    }
    temp_v0 = D_0064B4B4;
    if (temp_v0 != NULL) {
        temp_v0->word10C = 0;
    }
}
