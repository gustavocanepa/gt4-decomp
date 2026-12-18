#include "types.h"

struct Sub { char pad[1]; };
struct S { char pad[0x104]; Sub sub; };

extern "C" Sub *ui__add0x104ToInput_002964F8(S *arg0) {
    return &arg0->sub;
}
