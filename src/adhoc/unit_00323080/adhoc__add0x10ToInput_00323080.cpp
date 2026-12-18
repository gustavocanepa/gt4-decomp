#include "types.h"

struct Sub { char pad[1]; };
struct S { char pad[0x10]; Sub sub; };

extern "C" Sub *adhoc__add0x10ToInput_00323080(S *arg0) {
    return &arg0->sub;
}
