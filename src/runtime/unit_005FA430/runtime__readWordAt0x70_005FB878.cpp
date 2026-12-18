#include "types.h"
struct runtime__readWordAt0x70_005FB878Layout {
    char pad0[0x70];
    s32 unk70;
};

extern "C" s32 runtime__readWordAt0x70_005FB878(struct runtime__readWordAt0x70_005FB878Layout *object) {
    return object->unk70;
}
