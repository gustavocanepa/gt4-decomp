#include "gt4/mpegif.h"
typedef int s32;

extern void *D_0064C4AC;
extern void *D_00650000;
extern void *D_00654D8C;
extern void *mpegif__vtable;
extern "C" void func_00574EE8(void *);
extern "C" void func_00578908(void *);
extern "C" void func_0054F7A0(void *);
extern "C" void free(void *);
extern "C" void func_005633A8(void);
extern "C" void func_005ADCB0(void *);
extern "C" void func_00578E98(void *, s32);
extern "C" void func_00574DA8(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void mpegif__dtor(void *self, s32 deleteFlags) {
    ((struct mpegif *)self)->unk408 = &mpegif__vtable;
    ((struct mpegif *)self)->unk3E4 = 0x0;
    func_00574EE8((char *)self + 0x320);
    func_00578908(((struct mpegif *)self)->unk3CC);
    func_0054F7A0(((struct mpegif *)self)->unk3E8);
    free(((struct mpegif *)self)->unk3D4);
    free(((struct mpegif *)self)->unk3D8);
    free(((struct mpegif *)self)->unk3DC);
    if (*(void **)((char *)&D_00650000 + -0x3b58) == 0) {
        func_005633A8();
    }
    func_005ADCB0(*(void **)(&D_0064C4AC));
    *(void **)(&D_0064C4AC) = (void *)(-0x1);
    func_005ADCB0(((struct mpegif *)self)->unk400);
    ((struct mpegif *)self)->unk400 = (void *)(-0x1);
    func_005ADCB0(*(void **)(&D_00654D8C));
    *(void **)(&D_00654D8C) = (void *)(-0x1);
    func_00578E98((char *)self + 0x380, 0x2);
    func_00574DA8((char *)self + 0x350, 0x2);
    func_00574DA8((char *)self + 0x320, 0x2);
    func_00574DA8((char *)self + 0x2f0, 0x2);
    func_00574DA8((char *)self + 0x2c0, 0x2);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
