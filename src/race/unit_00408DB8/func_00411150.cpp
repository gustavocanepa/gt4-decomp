/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;
typedef unsigned char u8;

struct Obj {
    s32 p0;
    char pad4[4];
    s32 p8;
    s32 *pC;
    char pad10[0x110 - 0x10];
    f32 dt;
};

extern "C" f32 race__forwardWordAt0x0ToReadFloatAt0x48(s32);
extern "C" f32 race__forwardWordAt0x0ToReadFloatAt0x4C(s32);
extern "C" u8 race__readU8At0x30(s32);
extern "C" u8 race__readU8At0x31(s32);
extern "C" u8 race__readU8At0x32(s32);
extern "C" u8 race__readU8At0x33(s32);
extern "C" void func_00386030(s32 *, s32, s32);
extern "C" f32 *race__readWordAt0x0Plus0x74_00386388(s32);

extern "C" void func_00411150(Obj *o, s32 flag) {
    if (flag == 0) {
        return;
    }
    if (race__readU8At0x30(*o->pC) == 0 && race__readU8At0x31(*o->pC) == 0) {
        f32 a = race__forwardWordAt0x0ToReadFloatAt0x48(o->p0);
        if (__builtin_fabsf(a - race__forwardWordAt0x0ToReadFloatAt0x4C(o->p0)) < 0x1.921fb4p+0f) {
            *race__readWordAt0x0Plus0x74_00386388(o->p8) += o->dt;
            if (*race__readWordAt0x0Plus0x74_00386388(o->p8) > 0.25f) {
                f32 z = 0.0f;
                if (race__forwardWordAt0x0ToReadFloatAt0x48(o->p0) > z) {
                    func_00386030(o->pC, 0, 4);
                    *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                } else if (race__forwardWordAt0x0ToReadFloatAt0x4C(o->p0) < z) {
                    func_00386030(o->pC, 1, 4);
                    *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                } else {
                    f32 n = -race__forwardWordAt0x0ToReadFloatAt0x48(o->p0);
                    if (n < race__forwardWordAt0x0ToReadFloatAt0x4C(o->p0)) {
                        func_00386030(o->pC, 0, 4);
                        *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                    } else {
                        func_00386030(o->pC, 1, 4);
                        *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                    }
                }
            }
        } else {
            f32 z = 0.0f;
            if (race__forwardWordAt0x0ToReadFloatAt0x4C(o->p0) < z) {
                *race__readWordAt0x0Plus0x74_00386388(o->p8) += o->dt;
                if (*race__readWordAt0x0Plus0x74_00386388(o->p8) > 2.0f) {
                    func_00386030(o->pC, 1, 7);
                    *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                }
            } else if (race__forwardWordAt0x0ToReadFloatAt0x48(o->p0) > z) {
                *race__readWordAt0x0Plus0x74_00386388(o->p8) += o->dt;
                if (*race__readWordAt0x0Plus0x74_00386388(o->p8) > 2.0f) {
                    func_00386030(o->pC, 0, 7);
                    *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
                }
            } else {
                *race__readWordAt0x0Plus0x74_00386388(o->p8) = z;
            }
        }
    }
    u8 s0 = race__readU8At0x30(*o->pC);
    if (s0 != race__readU8At0x32(*o->pC) || race__readU8At0x31(*o->pC) != race__readU8At0x33(*o->pC)) {
        *race__readWordAt0x0Plus0x74_00386388(o->p8) = 0;
    }
}
