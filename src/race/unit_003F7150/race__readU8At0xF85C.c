#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_003FA228_arg0 {
    char pad0[0xF85C];
    u8 unkF85C;
};

u8 race__readU8At0xF85C(struct func_003FA228_arg0 *arg0) {
    return arg0->unkF85C;
}
