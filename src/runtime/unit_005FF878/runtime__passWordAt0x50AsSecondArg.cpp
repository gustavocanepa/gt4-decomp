#include "types.h"

struct Obj {
    char pad[0x50];
    s32 unk50;
};

extern "C" s32 func_004ED410(struct Obj *arg0, s32 arg1);

extern "C" s32 runtime__passWordAt0x50AsSecondArg(struct Obj *arg0) {
    return func_004ED410(arg0, arg0->unk50);
}
