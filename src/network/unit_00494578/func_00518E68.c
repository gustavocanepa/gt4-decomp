/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#include "player_range.h"
#include "sync_entry.h"

void func_00518FA8(PlayerRange *);
PlayerRange *func_0051B8A8(void *, u32);
PlayerRange *func_0051B968(void *, u32);
s32 func_0051BAE0(SyncSession *, s32);

void func_00518E68(SyncSession *arg0, u32 arg1) {
    PlayerRange *var_s1;

    var_s1 = func_0051B8A8(arg0, arg1);
    if ((var_s1 != 0) || (var_s1 = func_0051B968(arg0, arg1), (var_s1 != 0))) {
        var_s1->word4 = 0x1000;
        func_0051BAE0(arg0, -1);
        func_00518FA8(var_s1);
    }
}
