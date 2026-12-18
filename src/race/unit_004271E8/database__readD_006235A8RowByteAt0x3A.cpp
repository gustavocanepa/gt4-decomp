#include "types.h"

struct Obj {
    char pad[0x60];
    s64 key;
};

struct Rec {
    char pad[0x3A];
    u8 value;
    char tail[0x5];
};

extern char D_006235A8[];
extern "C" void SPEC_DATABASE__DatabaseStorage__getRow(void *, s64, void *);

extern "C" s32 database__readD_006235A8RowByteAt0x3A(Obj *self) {
    Rec rec;
    if (self->key == -1)
        return -1;
    SPEC_DATABASE__DatabaseStorage__getRow(D_006235A8, self->key, &rec);
    return rec.value;
}
