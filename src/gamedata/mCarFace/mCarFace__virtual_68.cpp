#include "types.h"

struct RefCounter;

struct Struct_0013A548 {
    char pad0[0xCC];
    s32 unkCC;
    char pad1[0x2A4 - 0xD0];
    s32 unk2A4;
    s32 unk2A8;
};

extern "C" void mTextFace__noOp(Struct_0013A548 *self);
extern "C" void mCarGarageHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarModelHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mCarModelHandle__destroy(void *arg0, int arg1);
extern "C" void RefHandle__initRetained_002106E0(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00210710(void *arg0, int arg1);
extern "C" void gamedata__callWithNonzeroWordAt0x2A4_0013A548(Struct_0013A548 *arg0);
extern "C" void gamedata__callWithNonzeroWordAt0x2A4_0013A650(Struct_0013A548 *arg0);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void mCarFace__virtual_68(Struct_0013A548 *self) {
    s32 buf[4];
    s32 zero;
    s32 zero2;
    s32 zero3;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    mTextFace__noOp(self);
    zero = 0;
    mCarGarageHandle__initRetained(buf, &zero);
    dst = &self->unk2A8;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *dst = newVal;
    }
    mCarGarageHandle__destroy(buf, 2);
    zero2 = 0;
    mCarModelHandle__initRetained(buf, &zero2);
    dst = &self->unk2A4;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *dst = newVal;
    }
    mCarModelHandle__destroy(buf, 2);
    zero3 = 0;
    RefHandle__initRetained_002106E0(buf, &zero3);
    dst = &self->unkCC;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *dst = newVal;
    }
    RefHandle__destroy_00210710(buf, 2);
    gamedata__callWithNonzeroWordAt0x2A4_0013A548(self);
    gamedata__callWithNonzeroWordAt0x2A4_0013A650(self);
}
