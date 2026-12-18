#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void pglFlush(void);
extern "C" void func_004A4910(void);
extern "C" s32 GSBuffer__getBufferWidth(void *);
extern "C" void func_004A4100(s32, s32, s32, s32);
extern "C" void pgluTexSize_setTW_TH(s32, s32);
extern "C" void pgluTexRegion_SetClampSettings(s32, s32, s32);
extern "C" void func_004A4550(s32, s32);

struct func_00105728_arg0 {
    char pad0[0x4];
    s32 unk4;
    char pad8[0x8];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
};

extern "C" void func_00105728(s32 *arg0) {
    pglFlush();
    func_004A4910();
    func_004A4100(0, *(s32 *)(char *)arg0, ((struct func_00105728_arg0 *)arg0)->unk4, GSBuffer__getBufferWidth(arg0));
    pgluTexSize_setTW_TH((((struct func_00105728_arg0 *)arg0)->unk10 + ((struct func_00105728_arg0 *)arg0)->unk18), (((struct func_00105728_arg0 *)arg0)->unk14 + ((struct func_00105728_arg0 *)arg0)->unk1C));
    pgluTexRegion_SetClampSettings(0, 0, (((struct func_00105728_arg0 *)arg0)->unk10 + ((struct func_00105728_arg0 *)arg0)->unk18) - 0x1);
    pgluTexRegion_SetClampSettings(0x1, 0, (((struct func_00105728_arg0 *)arg0)->unk14 + ((struct func_00105728_arg0 *)arg0)->unk1C) - 0x1);
    func_004A4550(0x4, 0x2);
    func_004A4550(0x5, 0x2);
    func_004A4550(0x1, 0);
    func_004A4550(0x7, 0);
}
