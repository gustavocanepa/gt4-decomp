#include "types.h"

extern "C" void libstream__writeWordAt0x0(s32 *arg0, s32 arg1);
extern "C" f32 mBlockTransition__getBlock(s32 *arg0, f32 fparg0, f32 fparg1);

struct func_003CCB60_arg0 {
    char pad0[0x96D0];
    s32 unk96D0;
};

extern "C" void func_003CCB60(void *arg0, f32 fparg0, f32 fparg1) {
    s32 sp0;
    struct func_003CCB60_arg0 *self = (struct func_003CCB60_arg0 *)arg0;

    libstream__writeWordAt0x0(&sp0, self->unk96D0);
    mBlockTransition__getBlock(&sp0, fparg0, fparg1);
    self->unk96D0 = sp0;
}
