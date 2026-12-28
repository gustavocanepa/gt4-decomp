#include "types.h"
#include "sync_session.h"

struct Disp_0064B4B8 {
    char pad0[8];
    s32 (*f8)(void *, s32, void *, void *);
    s32 (*fC)(void *, s32, s32, void *, void *);
};

extern void *D_0064B4B8;
extern s32 D_0064B47C;

extern "C" void func_005325C8(s32 arg0, SyncSession *arg1, s32 arg2, unsigned char *arg3, s32 arg4);
extern "C" s32 func_00536B40();

extern "C" void func_00536A78(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 sp[4];
    s32 temp_s0;

    temp_s0 = arg0 & 0xFFFF;
    sp[0] = -1;
    if (((struct Disp_0064B4B8 *)D_0064B4B8)->f8(((SyncSession *)arg3)->transport, temp_s0, sp, D_0064B4B8) == 0) {
        if (((struct Disp_0064B4B8 *)D_0064B4B8)->fC(((SyncSession *)arg3)->transport, temp_s0, sp[0], (void *)(D_0064B47C + 0x60), (void *)(D_0064B47C + 0x68)) == 0) {
            func_005325C8(func_00536B40(), (SyncSession *)arg3, temp_s0, (unsigned char *)arg1, arg2);
        }
    }
}
