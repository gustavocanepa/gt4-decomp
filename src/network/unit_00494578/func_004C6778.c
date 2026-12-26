#include "types.h"
#include "conversion_candidate.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void func_004C3F90(void *, s32);                /* extern */
s32 func_004C6838(ConversionContext *, u16 *, unsigned *, char *, unsigned *, unsigned *); /* extern */
unsigned *func_004C86E0(void *, s32);                    /* extern */

s32 func_004C6778(void *context, u16 *arg1, unsigned *arg2, void *output) {
    ConversionContext *arg0 = context;
    char *arg3 = output;
    unsigned *temp_a5;
    unsigned *temp_s1;

    func_004C3F90(arg3, 0x4A0);
    temp_s1 = func_004C86E0(arg0->dictionary, 1);
    temp_a5 = func_004C86E0(arg0->dictionary, 1);
    if ((temp_s1 == 0) || (temp_a5 == 0)) {
        return 0x80000508;
    }
    return func_004C6838(arg0, arg1, arg2, arg3, temp_s1, temp_a5);
}
