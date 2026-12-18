#include "types.h"

struct Obj {
    char pad[0x466];
    s8 unk466;
    s8 unk467;
};

extern "C" void race__writeBytePairAt0x466And0x467(Obj *arg0, s8 arg1) {
    arg0->unk466 = arg1;
    arg0->unk467 = 0;
}
