#include "types.h"

struct Obj {
    char pad[0x100];
    s32 unk100;
    s32 unk104;
};

extern "C" s32 engine__readWordAt0x100(struct Obj *object) {
    return object->unk100;
}

extern "C" void engine__writeWordAt0x100(struct Obj *object, s32 arg1) {
    object->unk100 = arg1;
}

extern "C" s32 engine__readWordAt0x104(struct Obj *object) {
    return object->unk104;
}

extern "C" void engine__writeWordAt0x104(struct Obj *object, s32 arg1) {
    object->unk104 = arg1;
}
