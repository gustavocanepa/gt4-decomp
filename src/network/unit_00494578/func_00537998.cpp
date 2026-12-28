#include "types.h"
#include "sync_entry.h"


extern "C" int func_00537150(SyncSession *,int,int,void *);
extern "C" int func_00537458(SyncSession *,int,int,void *);
extern "C" int func_00537628(SyncSession *,int,int,void *);
extern "C" int func_00537058(SyncSession *,int,int,void *);
extern "C" int func_00537188(SyncSession *,int,int,void *);
extern "C" int func_00537278(SyncSession *,int,int,void *);
extern "C" int func_00537770(SyncSession *,int,int,void *);
extern "C" int func_00530630(SyncSession *,int,int,void *);
extern "C" int func_00530B00(SyncSession *,int,int,void *);
extern void *D_0064B4AC;

extern "C" s32 func_00537F80(unsigned int arg0, unsigned int arg1, s32 arg2);

extern "C" void func_00537998(void) {
    func_00537F80(0, 0, (s32)func_00537150);
    func_00537F80(1, 0, (s32)func_00537458);
    func_00537F80(2, 0, (s32)func_00537628);
    func_00537F80(0x10, 0, (s32)func_00537058);
    func_00537F80(0x13, 0, (s32)func_00537188);
    func_00537F80(0x14, 0, (s32)func_00537278);
    func_00537F80(0x16, 0, (s32)func_00537770);
    func_00537F80(0x19, 0, (s32)func_00530630);
    func_00537F80(0x1A, 0, (s32)func_00530B00);

    if (D_0064B4B4 != 0) {
        func_00537F80(0xF, 0, (s32)D_0064B4B4->fF0);
        func_00537F80(0x12, 0, (s32)D_0064B4B4->fEC);
        func_00537F80(3, 0, (s32)D_0064B4B4->fB0);
        func_00537F80(4, 0, (s32)D_0064B4B4->fB4);
        func_00537F80(5, 0, (s32)D_0064B4B4->fB8);
        func_00537F80(9, 0, (s32)D_0064B4B4->fBC);
        func_00537F80(0xA, 0, (s32)D_0064B4B4->fC0);
        func_00537F80(0xB, 0, (s32)D_0064B4B4->fC4);
        func_00537F80(0xC, 0, (s32)D_0064B4B4->fC8);
        func_00537F80(0xD, 0, (s32)D_0064B4B4->fCC);
        func_00537F80(0xE, 0, (s32)D_0064B4B4->fD0);
        func_00537F80(0x15, 0, (s32)D_0064B4B4->fD4);
        func_00537F80(0x17, 0, (s32)D_0064B4B4->fD8);
    }

    if (D_0064B4AC != 0) {
        func_00537F80(0x18, 0, *(s32 *)((char *)D_0064B4AC + 0x40));
        func_00537F80(0x1B, 0, *(s32 *)((char *)D_0064B4AC + 0x44));
        func_00537F80(0x1C, 0, *(s32 *)((char *)D_0064B4AC + 0x48));
        func_00537F80(0x1D, 0, *(s32 *)((char *)D_0064B4AC + 0x4C));
        func_00537F80(0x1E, 0, *(s32 *)((char *)D_0064B4AC + 0x50));
        func_00537F80(0x1F, 0, *(s32 *)((char *)D_0064B4AC + 0x54));
        return (void)func_00537F80(0x20, 0, *(s32 *)((char *)D_0064B4AC + 0x58));
    }

}
