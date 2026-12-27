#include "types.h"

struct S { char pad[0x180]; void *rng; };

extern "C" void func_00380E40(S *arg0, void *rng) {
    arg0->rng = rng;
}
