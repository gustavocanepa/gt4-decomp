#include "types.h"

struct Obj {
    char pad[0x14];
    s16 unk14;
};

extern "C" s16 race__readS16At0x14Via0x0(Obj **arg0) {
    return (*arg0)->unk14;
}
