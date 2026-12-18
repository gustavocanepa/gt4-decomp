#include "types.h"

struct Info {
    char pad0[0x2];
    u8 unk2;
    char pad3[0xD];
};

struct Global;

struct Obj {
    char pad0[0xB8];
    s64 id;
};

extern Global D_006235A8;

extern "C" void SPEC_DATABASE__DatabaseStorage__getRow(Global *g, s64 id, Info *info);

extern "C" s32 database__readRowByteAt0x2_00446720(Obj *self) {
    s64 id = self->id;
    if (id == -1) {
        return -1;
    }
    Info info;
    SPEC_DATABASE__DatabaseStorage__getRow(&D_006235A8, id, &info);
    return info.unk2;
}
