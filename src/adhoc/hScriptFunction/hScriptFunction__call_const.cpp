#include "types.h"

struct RefCounter;

extern "C" void hThread__allocateHandle(void *arg0);
extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" s32 hThread__execCode(void *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5);
extern "C" void hThreadHandle__destroy(void *arg0, int arg1);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

/* Layout backed by include/gt4/hScriptFunction.h and config/class_layout.json (size 0x10):
 *   0x00: ref_count
 *   0x04: vtable (hScriptFunction)
 *   0x08: unk8
 *   0x0C: bytecode / code pointer passed to hThread__execCode
 */
struct hScriptFunctionLayout {
    void *ref_count;
    void *vtable;
    s32 unk8;
    s32 bytecode;
};

extern "C" void hScriptFunction__call_const(hScriptFunctionLayout *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s5;
    s32 *p_s6;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;

    hThread__allocateHandle(buf0);
    p_s6 = buf2;
    v_s0 = buf0[0];
    p_s5 = buf1;
    RefHandle__initEmpty_0030BB18(p_s6);
    hThread__execCode(p_s5, v_s0, &arg0->bytecode, p_s6, arg2, arg3);
    if (arg1 != p_s5) {
        newVal = *p_s5;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg1 = newVal;
    }
    RefHandle__destroy_00309378(p_s5, 2);
    RefHandle__destroy_00309378(p_s6, 2);
    hThreadHandle__destroy(buf0, 2);
}
