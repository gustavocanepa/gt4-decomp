#include "types.h"

struct Inner {
    char pad[0x12];
    s16 unk12;
};

struct Obj {
    Inner *ptr;
};

extern "C" s16 race__readS16At0x12Via0x0(Obj *arg0) {
    return arg0->ptr->unk12;
}
