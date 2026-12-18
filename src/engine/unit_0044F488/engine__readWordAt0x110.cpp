#include "types.h"
struct engine__readWordAt0x110Layout {
    char pad0[0x110];
    s32 unk110;
};

extern "C" s32 engine__readWordAt0x110(struct engine__readWordAt0x110Layout *object) {
    return object->unk110;
}
