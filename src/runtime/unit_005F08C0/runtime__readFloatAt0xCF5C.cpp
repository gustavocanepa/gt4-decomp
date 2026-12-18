#include "types.h"

struct func_005F3D38_arg0 {
    char pad0[0xCF5C];
    f32 unkCF5C;
};

extern "C" f32 runtime__readFloatAt0xCF5C(struct func_005F3D38_arg0 *arg0) {
    return arg0->unkCF5C;
}
