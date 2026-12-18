#include "types.h"

struct Sub { char pad[1]; };
struct S { char pad[0xF4]; Sub sub; };

extern "C" Sub *ui__add0xF4ToInput(S *arg0) {
    return &arg0->sub;
}
