#include "gt4/mMethodDefine.h"
typedef int s32;

/* Layout backed by include/gt4/mMethodDefine.h and config/class_layout.json (size 0x10):
 *   0x00..0x07: base (ref_count, vtable)
 *   0x08: sym_id
 *   0x0C: target code pointer (size 4)
 */
struct mMethodDefineLayout {
    void *ref_count;
    void *vtable;
    s32 sym_id;
    void *target;
};

extern "C" void func_002F4210(void *arg0, s32 arg1);
extern "C" void mDefine__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mMethodDefine__vtable;

extern "C" void mMethodDefine__dtor(void *arg0, s32 deleteFlags) {
    mMethodDefineLayout *self = (mMethodDefineLayout *)arg0;
    self->vtable = &mMethodDefine__vtable;
    func_002F4210(&self->target, 2);
    mDefine__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return func_00326798(arg0, 0x10, 4, "RefCounter");
    }
}
