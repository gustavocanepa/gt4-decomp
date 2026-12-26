#include "types.h"
#include "libstream/thread.h"

extern "C" void func_00555208(void *);

struct func_00555180_self {
    char pad0[0x4D4];
    s32 unk4D4;
    s32 unk4D8;
    s32 unk4DC;
    s32 unk4E0;
    char pad4E4[4];
    MemoryRange unk4E8;
};

extern "C" void func_00555180(char *arg0) {
    struct func_00555180_self *self = (struct func_00555180_self *)arg0;
    Thread *r;

    self->unk4DC = 0;
    self->unk4E0 = 1;
    self->unk4D8 = 0;
    self->unk4D4 = 0;
    r = func_005750C0(self->unk4E8, func_00578610(func_00578B50(3, 0)));
    r->callback = ThreadCallback(func_00555208, 0);
    func_005788B8(r);
}
