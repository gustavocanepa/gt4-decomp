/* Marks the free ids and streams of a player's ranges as allocated to it. */
#include "types.h"
#include "player_range.h"
#include "stream_record.h"
#include "sync_entry.h"

extern "C" StreamRecord *func_00515EC8(u32 index);

extern "C" void func_00518FA8(PlayerRange *range) {
    if (range != 0) {
        if (range->entryStart < SYNC_ENTRY_COUNT) {
            for (s32 i = 0; i < range->entryCount; i++) {
                if (D_00854038.states[i + range->entryStart] == 0) D_00854038.states[i + range->entryStart] = 1;
            }
        }
        if (range->start < 0x200) {
            for (u32 j = 0; j < range->count; j++) {
                StreamRecord *r = func_00515EC8(j + range->start);
                if (r != 0) r->state = 1;
            }
        }
    }
}
