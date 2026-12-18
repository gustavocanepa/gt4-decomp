#include "types.h"

struct V3 { f32 x, y, z; };

struct Opt {
    char pad0[0xC0];
    void *c0;
    void *c4;
    void *c8;
    char pad1[0x30];
    s32 fc;
    char pad2[4];
    s32 f104;
    char pad3[8];
    V3 w;
    f32 f11C;
};

extern "C" void mColorChipFace__noOp(void *, s32, s32);
extern "C" f32 ui__readFloatAt0x88(void *);
extern "C" void mWidget__setOpacity(void *, f32);
extern "C" void *func_0057B0F8(void *, f32, f32);
extern "C" void func_0025BA08(void *, f32);
extern "C" void func_0025B500(void *, f32 *, f32 *, f32 *, f32 *);
extern "C" void func_0025B538(void *, f32, f32, f32, f32);

extern "C" void mOptionMenu__virtual_69(Opt *arg0, s32 arg1) {
    f32 sv[4];

    mColorChipFace__noOp(arg0, arg1, 0);
    if (arg0->fc != 0) {
        if (arg0->c0 != 0) {
            f32 t = ui__readFloatAt0x88(arg0->c0);
            if (t < 1.0f) {
                f32 x = t + 0x1.999998p-4f;
                if (x >= 1.0f) {
                    x = 1.0f;
                }
                mWidget__setOpacity(arg0->c0, x);
            }
        }
    }
    if (arg0->c4 != 0) {
        if (arg0->fc != 0) {
            if (arg0->f104 != 0) {
                V3 *s0 = &arg0->w;
                func_0057B0F8(s0, arg0->f11C, 0x1.999998p-2f);
                func_0025BA08(arg0->c4, s0->z);
                if (arg0->c8 != 0) {
                    func_0025B500(arg0->c4, sv, sv + 1, sv + 2, sv + 3);
                    func_0025B538(arg0->c8, sv[0] + 4.0f, sv[1] + 4.0f, sv[2], sv[3]);
                }
            }
        }
    }
}
