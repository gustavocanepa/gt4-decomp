#include "types.h"

struct Inner {
    char pad0[0x20];
    s32 unk20;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mMemoryCardManager__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_001D28A0(s32 arg0);
extern "C" void media__clearWordAtGlobal0x618D78(void);
extern "C" void mMemoryCardManagerHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMemoryCardManager__clearAutoSaveDisabled(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mMemoryCardManager__initHandleFromCast(&buf);
    p = buf.ptr;
    func_001D28A0(p->unk20);
    media__clearWordAtGlobal0x618D78();
    mMemoryCardManagerHandle__destroy(&buf, 2);
}
