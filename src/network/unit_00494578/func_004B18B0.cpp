/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
#include "disc_file_state.h"
extern "C" s32 func_0057F260(const char *) throw();
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern "C" void func_004B18B0(DiscFileState *self, char *dst) {
    s32 a = func_0057F260(self->a8);
    s32 b = func_0057F260((const char *)self->b4);
    func_005A4724(dst, self->a8, a);
    dst += a;
    if (a != 0 && dst[-1] != 0x2F) {
        *dst = 0x2F;
        dst++;
    }
    func_005A4724(dst, (const char *)self->b4, b);
    dst[b] = 0;
}
