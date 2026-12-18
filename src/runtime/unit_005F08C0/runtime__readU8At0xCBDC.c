#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F4FC0_arg0 {
    char pad0[0xCBDC];
    u8 unkCBDC;
};

u8 runtime__readU8At0xCBDC(struct func_005F4FC0_arg0 *arg0) {
    return arg0->unkCBDC;
}
