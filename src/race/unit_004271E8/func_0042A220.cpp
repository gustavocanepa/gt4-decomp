#include "types.h"

struct Obj {
    s32 unk0;
    void *data;
};

extern "C" s32 race__readU16At0x16Via0x4(Obj *self);

extern "C" s32 func_0042A220(Obj *self, s32 i) {
    if (self->data == 0) {
        return 0;
    }
    if (i < 0) {
        return 0;
    }
    return i < race__readU16At0x16Via0x4(self);
}
