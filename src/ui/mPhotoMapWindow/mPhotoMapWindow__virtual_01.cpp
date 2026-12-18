#include "types.h"

struct VEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *self);
};

struct S {
    int pad0;
    VEntry *vt;
};

extern "C" void hModule__cleanup(void *arg0);
extern "C" int ui__readWordAt0xA4_00206868(S *arg0);
extern "C" void func_00206D18(s32 arg0);
extern "C" s32 ui__readWordAt0x5C_0025C300(S *arg0);

extern "C" void mPhotoMapWindow__virtual_01(S *self) {
    hModule__cleanup(self);
    S *p = (S *)ui__readWordAt0xA4_00206868(self);
    if (p != 0) {
        do {
            VEntry *e = &p->vt[2];
            e->fn((char *)p + e->delta);
            p = (S *)ui__readWordAt0x5C_0025C300(p);
        } while (p != 0);
    }
    func_00206D18((s32)self);
}
