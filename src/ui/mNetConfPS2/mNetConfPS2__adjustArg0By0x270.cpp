#include "types.h"

/* Layout backed by include/gt4/mNetConfPS2.h and config/class_fields.json:
 *   mNetConfPS2: offset 0x270 is unk270 buffer of 0x100 bytes
 */
struct mNetConfPS2Layout {
    char pad[0x270];
    char unk270[0x100];
};

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void mNetConfPS2__adjustArg0By0x270(mNetConfPS2Layout *arg0, void *arg1) {
    func_005A6AB0(arg0->unk270, arg1, 0x100);
}
