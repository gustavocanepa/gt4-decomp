/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

typedef int s32;

struct Obj {
    char pad0[4];
    s32 vt;
    char pad8[0x9C - 8];
    s32 f9C;
    s32 fA0;
    char padA4[0xA8 - 0xA4];
    char fA8[0xE8 - 0xA8];
    s32 fE8;
    char fEC[0x11C - 0xEC];
    char f11C[0x14C - 0x11C];
    Thread *f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    char f164[0x178 - 0x164];
    char f178[0x18C - 0x178];
    char f18C[0x1A0 - 0x18C];
    char f1A0[0x1B4 - 0x1A0];
    char f1B4[0x1C8 - 0x1B4];
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    s32 f1D8;
    char pad1DC[0x2A4 - 0x1DC];
    char f2A4[0x864 - 0x2A4];
    char f864[0x870 - 0x864];
    s32 f870;
    char pad874[0x89C - 0x874];
    s32 f89C;
    s32 f8A0;
    s32 f8A4;
    s32 f8A8;
    char f8AC[4];
};

struct Sub { s32 a; s32 b; };

extern "C" int mCarModel__structor_0(Obj *);
extern "C" void func_00154B60(void *, void *) throw();
extern "C" s32 func_001D4FC8(void *);
extern "C" void func_001D5078(void *);
extern "C" void func_001D51A0(void *);
extern "C" s32 ShowRoomCar__structor_0(void *);
extern "C" void func_00450980(void *);
extern "C" void func_00451998(void *, s32);
extern "C" void func_004AFBF8(void *);
extern "C" void func_00574D78(void *);
extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_00155080(void *);
extern char mCarModelPS2__vtable[];

extern "C" int mCarModelPS2__structor_0(Obj *self) {
    char *p1 = self->fEC;
    Sub *p9C = (Sub *)&self->f9C;
    char *p3 = self->f8AC;
    char *p4 = self->f2A4;
    mCarModel__structor_0(self);
    self->vt = (s32)mCarModelPS2__vtable;
    p9C->b = 0xB4000;
    p9C->a = 0;
    func_004AFBF8(self->fA8);
    self->fE8 = 0;
    func_00574D78(p1);
    func_00574D78(self->f11C);
    self->f14C = 0;
    self->f150 = 0;
    self->f154 = 0;
    self->f158 = 0;
    self->f15C = 0;
    self->f160 = 0;
    func_00154B60(self->f164, p1);
    func_00154B60(self->f178, p1);
    func_00154B60(self->f18C, p1);
    func_00154B60(self->f1A0, p1);
    func_00154B60(self->f1B4, p1);
    self->f1D0 = 0;
    self->f1D4 = 0;
    self->f1D8 = 0;
    func_00450980(p4);
    ShowRoomCar__structor_0(self->f864);
    self->f870 = 0;
    self->f89C = 0;
    self->f8A0 = 0;
    self->f8A4 = 0;
    self->f8A8 = 0;
    func_001D4FC8(p3);
    p9C->a = (int)func_00575E60(0x40, self->fA0);
    func_00451998(p4, 0);
    self->f14C = func_00575098(ThreadDescriptor(func_00155080, self), 0);
    self->f158 = 1;
    func_005788B8(self->f14C);
    func_001D5078(p3);
    func_001D51A0(p3);
    self->f1C8 = 0;
    self->f1CC = 0;
}
