#include "types.h"

struct Obj {
    u8 pad[0x30];
    u8 unk30;
};

extern char D_00620478[];

extern "C" void *func_00359510(void *object) {
    Obj *arg0 = static_cast<Obj *>(object);
    return D_00620478 + arg0->unk30 * 0x54;
}
