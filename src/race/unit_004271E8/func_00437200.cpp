#include "types.h"

struct Obj {
    char pad[0x1114];
    s32 unk1114;
};

extern char D_00846370[];

extern "C" void lookupPairValueOrZero(void *arg0, s32 arg1);

extern "C" void func_00437200(struct Obj *arg0) {
    lookupPairValueOrZero(D_00846370, arg0->unk1114);
}
