#include "gt4/hModule.h"
typedef int s32;

extern void *hModule__vtable;
extern "C" void stl__Rb_tree__M_erase_005EEAF0(void *, void *);
extern "C" void *func_005EFEA0(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const void *);
extern "C" void RefCounter__releaseWeak(void *);
extern "C" void hObject__dtor(void *, s32);
static inline void member_0(char *m) {
    if (*(void **)(m + 0x8) != 0) {
        stl__Rb_tree__M_erase_005EEAF0(m, *(void **)((char *)*(void **)(m + 0x4) + 0x4));
        *(void **)((char *)*(void **)(m + 0x4) + 0x8) = *(void **)(m + 0x4);
        *(void **)((char *)*(void **)(m + 0x4) + 0x4) = 0x0;
        *(void **)((char *)*(void **)(m + 0x4) + 0xc) = *(void **)(m + 0x4);
        *(void **)(m + 0x8) = 0x0;
    }
    void *p0 = *(void **)(m + 0x4);
    void *r1 = func_005EFEA0();
    adhoc__deallocateAligned(p0, 0x18, 0x4, *(void **)(r1));
}

extern "C" void hModule__dtor(void *self, s32 deleteFlags) {
    ((struct hModule *)self)->unk4 = &hModule__vtable;
    member_0((char *)self + 0x18);
    if (((struct hModule *)self)->unk14 != 0) {
        RefCounter__releaseWeak(((struct hModule *)self)->unk14);
    }
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x2c, 0x4, "RefCounter");
    }
}
