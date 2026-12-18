#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6890_arg0 {
    char pad0[0xD30];
    f32 unkD30;
};

f32 runtime__readFloatAt0xD30(struct func_005F6890_arg0 *arg0) {
    return arg0->unkD30;
}
