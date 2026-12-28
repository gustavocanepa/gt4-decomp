#include "types.h"
#include "sync_entry.h"
void *memcpy(void *, const void *, unsigned int);

struct func_004FF5B0_temp_v1 {
    s32 unk0;
    s32 unk4;
};

void func_004FF5B0(SyncCompletionEvent *arg0) {
    struct func_004FF5B0_temp_v1 *temp_v1;

    temp_v1 = arg0->context;
    if (arg0->code == 0) {
        temp_v1->unk0 = 1;
        return;
    }
    temp_v1->unk4 = 1;
}
