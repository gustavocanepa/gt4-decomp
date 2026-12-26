/* compiler: ee-gcc2.96-nogcse */
/* Sends six leg values to the platform. A value outside -99..3099 sets that leg's bit in the returned
   mask, and nothing is sent. Otherwise the new lengths and commands become the previous ones, and the
   values go out as text (format D_006C8800), with the terminating zero. */
#include "libstream/motion_platform.h"

extern char D_006C8800[];
extern char D_00655290[];

struct func_00567018_a0;
extern "C" u32 func_00567018(struct func_00567018_a0 *obj, s32 key, s32 a2, u32 len, s32 a4);
extern "C" void func_0057DA20(char *, const char *, ...);
extern "C" int func_0057F260(char *);

extern "C" unsigned func_00557728(MotionPlatform *self, int *ids) {
    unsigned mask = 0;
    int i;
    for (i = 0; i < 6; i++) {
        if (ids[i] < -99 || ids[i] > 3099) mask |= 1u << i;
    }
    if (mask != 0) return mask;

    for (i = 0; i < 6; i++) {
        self->hist[0][i] = self->hist[2][i];
        self->hist[1][i] = self->hist[3][i];
    }

    char *buf = self->message;
    func_0057DA20(buf, D_006C8800, ids[0], ids[1], ids[2], ids[3], ids[4], ids[5]);
    int n = func_0057F260(buf);
    func_00567018((struct func_00567018_a0 *)D_00655290, self->id, (int)buf, n + 1, 0);
    return mask;
}
