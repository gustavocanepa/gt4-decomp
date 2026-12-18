#include "types.h"

struct func_0038BB50_arg0 {
    char pad0[0xE420];
    s32 unkE420;
};

extern "C" void race__writeWordAt0xE420(struct func_0038BB50_arg0 *arg0, s32 arg1) {
    arg0->unkE420 = arg1;
}
