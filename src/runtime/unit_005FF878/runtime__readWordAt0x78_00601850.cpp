#include "types.h"
struct runtime__readWordAt0x78_00601850Layout {
    char pad0[0x78];
    s32 unk78;
};

extern "C" s32 runtime__readWordAt0x78_00601850(struct runtime__readWordAt0x78_00601850Layout *object) {
    return object->unk78;
}
