#include "types.h"

extern "C" {
extern s32 HSymbol__nil_00325BD0;                           /* extern */
void acquireLock(s32 a0);                      /* extern */
void releaseLock(s32 a0);                      /* extern */
void RefHandle__initRetained_00323B30(s32 *a0, s32 *a1);            /* extern */
void RefHandle__destroy_00323B60(s32 *a0, s32 a1);             /* extern */
void RefCounter__retain(s32 p);                       /* extern */
void RefCounter__release(s32 p);                       /* extern */

void func_00325AE8(s32 arg0, u32 arg1, s32 *arg2) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    s32 *pa;
    s32 *pb;
    char *temp;
    s32 key;

    acquireLock(arg0);
    key = *arg2;
    temp = (char *)(arg0 + ((((arg1 >> 3) ^ key) & 0x7FF) * 0xC));
    pa = (s32 *)(temp + 0x30);
    if (*pa == (s32)arg1) {
        pb = (s32 *)(temp + 0x34);
        if (*pb == key) {
            *pa = 0;
            if (pb != &HSymbol__nil_00325BD0) {
                *pb = HSymbol__nil_00325BD0;
            }
            dst = (s32 *)(temp + 0x38);
            zero = 0;
            RefHandle__initRetained_00323B30(buf, &zero);
            if (dst != buf) {
                newVal = buf[0];
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *dst;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *dst = newVal;
            }
            RefHandle__destroy_00323B60(buf, 2);
        }
    }
    releaseLock(arg0);
}
}
