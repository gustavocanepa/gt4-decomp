#include "types.h"
#include "player_range.h"
#include "sync_entry.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern PlayerRange **D_00863770;

PlayerRange *func_0051B8A8(void *arg0, u32 arg1) {
    PlayerRange **temp_v0;
    SyncState *temp_v0_2;

    temp_v0_2 = D_0064B4B4;
    if ((temp_v0_2 != NULL) && (arg0 != 0) && (arg0 == temp_v0_2->session) && (arg1 < 0x40U)) {
        temp_v0 = D_00863770;
        if (temp_v0 != 0) {
            return temp_v0[arg1];
        }
    }
    return 0;
}
