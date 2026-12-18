#include "types.h"
struct network__readWordAt0xCLayout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 network__readWordAt0xC(struct network__readWordAt0xCLayout *object) {
    return object->unkC;
}
