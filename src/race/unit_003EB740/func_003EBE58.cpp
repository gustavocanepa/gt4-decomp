#include "types.h"

struct Obj003EBE58;

extern "C" char D_003EBE28[];
extern "C" void engine__writeWordPairAt0x198And0x194(Obj003EBE58 *arg0, void *arg1, s32 arg2);

extern "C" void func_003EBE58(Obj003EBE58 *arg0) {
    if (arg0 != 0) {
        engine__writeWordPairAt0x198And0x194(arg0, D_003EBE28, 0);
    }
}
