#include "types.h"
void *memcpy(void *, const void *, unsigned int);

void func_0042CD60(void *, float *);                 /* extern */
s32 func_0057F238(const char *, const char *);                        /* extern */

struct func_0042AAC0_arg0 {
    s32 unk0;
    char pad4[0x408];
    s32 unk40C;
    float *matrix;
    const char *name;
};

void func_0042AAC0(struct func_0042AAC0_arg0 *arg0, const char *arg1) {
    if (arg0->matrix != 0) {
        if (func_0057F238(arg1, arg0->name) == 0) {
            arg0->unk40C = 1;
            func_0042CD60(arg0, arg0->matrix);
            arg0->unk0 = 1;
        }
    } else {
        arg0->unk0 = 1;
    }
}
