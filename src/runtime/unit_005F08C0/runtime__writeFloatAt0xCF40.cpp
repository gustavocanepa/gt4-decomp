#include "types.h"

struct func_005F3BA8_arg0 {
    char pad0[0xCF40];
    f32 unkCF40;
};

extern "C" void runtime__writeFloatAt0xCF40(struct func_005F3BA8_arg0 *arg0, f32 arg1) {
    arg0->unkCF40 = arg1;
}
