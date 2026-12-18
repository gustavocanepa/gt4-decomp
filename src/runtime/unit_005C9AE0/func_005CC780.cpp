#include "types.h"

struct Obj {
    char pad[0x10];
    void *unk10;
};

extern "C" int race__passAddress0x6A5E10AsArg2(void *a0, void *a1);

extern "C" void func_005CC780(struct Obj *arg0) {
    race__passAddress0x6A5E10AsArg2(arg0->unk10, (void *)1);
}
