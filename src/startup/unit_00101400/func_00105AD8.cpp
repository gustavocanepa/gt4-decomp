#include "types.h"
struct A { char p[0x18]; s32 u18; char q[0x28 - 0x1C]; s32 u28; };
struct R { char p[0x10]; s32 u10, u14, u18, u1C; };
extern "C" void func_001054A0(void *, s32);
extern "C" void func_001056A0(void *);
extern "C" void func_00105728(void *);
extern "C" s32 func_00105918(void *);
extern "C" void pglPixelCenter(float, float);
extern "C" void pglPixelDomain(float, float, float, float);
extern "C" void func_004A4550(s32, s32);
extern "C" void pglPushAttrib(s32);
extern "C" void func_004A5688(void);
extern "C" void func_004A6788(float, float, float, float, float, float, float, float);
extern "C" void func_004AA1D8(float, float, float, float);
extern "C" void func_004AB040(s32);
extern "C" A *func_00105AD8(A *a, R *r, s32 x, s32 y) {
    s32 s4 = a->u28;
    func_001054A0(a, 0);
    pglPushAttrib(0x887);
    func_00105728(r);
    func_001056A0(a);
    pglPixelDomain(0.0f, 0.0f, 1.0f, 1.0f);
    pglPixelCenter(0.5f, 0.5f);
    func_004A4550(3, x);
    func_004A4550(2, y);
    func_004AB040(4);
    func_004AB040(6);
    func_004AB040(5);
    func_004AA1D8(1.0f, 1.0f, 1.0f, 1.0f);
    float f = (float)a->u18;
    func_004A6788(0.0f, 0.0f, f, (float)func_00105918(a), (float)r->u10, (float)r->u14, (float)(r->u10 + r->u18), (float)(r->u14 + r->u1C));
    func_004A5688();
    func_001054A0(a, s4);
    return a;
}
