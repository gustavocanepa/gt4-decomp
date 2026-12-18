#include "types.h"

struct Obj {
    char pad[0xC];
    void *vtbl;
};

extern char CarDataBase__vtable[];
extern "C" s32 engine__pass16AsArg2ToMemset(Obj *arg0);

extern "C" s32 CarDataBase__structor_0(Obj *arg0) {
    arg0->vtbl = CarDataBase__vtable;
    return engine__pass16AsArg2ToMemset(arg0);
}
