#include "types.h"

struct S { char pad[0xCC]; void *unkCC; };

extern "C" void func_0055D680(void *voice, void *arg1) {
    S *arg0 = (S *)voice;
    arg0->unkCC = arg1;
}
