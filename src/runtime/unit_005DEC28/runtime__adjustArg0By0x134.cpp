#include "types.h"

struct Vec4 {
    float x, y, z, w;
};

struct Obj {
    char pad[0x134];
    Vec4 unk134;
};

extern "C" void func_002030E8(Vec4 *arg0);

extern "C" void runtime__adjustArg0By0x134(struct Obj *arg0) {
    func_002030E8(&arg0->unk134);
}
