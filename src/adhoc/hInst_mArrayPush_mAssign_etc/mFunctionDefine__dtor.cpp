#include "gt4/mFunctionDefine.h"
typedef int s32;

/* Layout backed by include/gt4/mFunctionDefine.h and config/class_layout.json (size 0x10):
 *   0x00..0x07: base (ref_count, vtable)
 *   0x08: sym_id
 *   0x0C: target code pointer (size 4)
 */
struct mFunctionDefineLayout {
    void *ref_count;
    void *vtable;
    s32 sym_id;
    void *target;
};

extern "C" void hCodeHandle__destroy(void *arg0, s32 arg1);
extern "C" void mDefine__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mFunctionDefine__vtable;

extern "C" void mFunctionDefine__dtor(void *arg0, s32 deleteFlags) {
    mFunctionDefineLayout *self = (mFunctionDefineLayout *)arg0;
    self->vtable = &mFunctionDefine__vtable;
    hCodeHandle__destroy(&self->target, 2);
    mDefine__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x10, 4, "RefCounter");
    }
}
