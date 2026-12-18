#include "types.h"

struct func_003FA238_arg0 {
    char pad0[0x1003E];
    s16 unk1003E;
};

extern "C" void race__clearHalfwordAt0x1003E(struct func_003FA238_arg0 *arg0) {
    arg0->unk1003E = 0;
}
