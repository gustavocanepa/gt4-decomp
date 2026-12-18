#include "types.h"

struct Vec4 {
    f32 x, y, z, w;
};

extern "C" Vec4 *func_002030E8(Vec4 *arg0, Vec4 *arg1);

extern "C" void runtime__adjustArg0By0x144(void *arg0, Vec4 *arg1) {
    func_002030E8((Vec4 *)((char *)arg0 + 0x144), arg1);
}
