#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void hModule__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void hModule__clearModuleValue(s32 arg0);
extern "C" void hModuleHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void Module__clearStatic(void) {
    struct Buf00109C40 buf;

    hModule__initHandleFromCast(&buf);
    hModule__clearModuleValue(buf.unk0);
    hModuleHandle__destroy(&buf, 2);
}
