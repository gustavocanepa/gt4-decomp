#include "types.h"

extern char IfWidget__vtable[];
extern "C" void func_00250BF8(void *, void *);
extern "C" void mTransformHandle__initRetained(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mTransformHandle__destroy(void *, s32);
extern "C" void func_005DD9C0(void *);

struct IfWidget {
    char pad0[0x60];
    char field60[8];
    s32 field68;
};

extern "C" void IfWidget__structor_0(IfWidget *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *v_s1;
    s32 *p_s3;
    s32 v_s0;
    v_s1 = &arg0->field68;
    buf0[0] = (s32)&IfWidget__vtable;
    buf0[1] = (s32)arg0;
    func_00250BF8(arg1, buf0);
    p_s3 = buf1;
    buf2[0] = 0;
    mTransformHandle__initRetained(p_s3, buf2);
    if (v_s1 != p_s3) {
        v_s0 = *p_s3;
        if (v_s0 != 0) {
            RefCounter__retain(v_s0);
        }
        if (*v_s1 != 0) {
            RefCounter__release(*v_s1);
        }
        *v_s1 = v_s0;
    }
    mTransformHandle__destroy(p_s3, 0x2);
    func_005DD9C0(arg0->field60);
}
