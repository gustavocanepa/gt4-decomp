#include "types.h"
struct engine__readWordAt0x440Layout {
    char pad0[0x440];
    s32 unk440;
};

extern "C" s32 engine__readWordAt0x440(struct engine__readWordAt0x440Layout *object) {
    return object->unk440;
}
