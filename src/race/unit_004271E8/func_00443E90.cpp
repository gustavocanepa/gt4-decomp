#include "types.h"

struct Obj {
    char pad[0x88];
    void *items[1];
};

extern "C" char *func_00449AF8(void *, s32);

extern "C" const char *func_00443E90(Obj *self, s32 arg1, s32 idx) {
    void *p = self->items[idx];
    if (p == 0)
        return 0;
    return func_00449AF8(p, arg1);
}
