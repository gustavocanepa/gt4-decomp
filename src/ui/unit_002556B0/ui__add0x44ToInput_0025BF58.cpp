#include "types.h"

struct Sub { char pad[1]; };
struct S { char pad[0x44]; Sub sub; };

extern "C" Sub *ui__add0x44ToInput_0025BF58(S *arg0) {
    return &arg0->sub;
}
