/* Checksum of a disc sector: the sum of each byte times its place, counted from 1. */
#include "types.h"

s32 func_00548D20(const u8 *sector) {
    s32 next;
    s32 i;
    s32 sum;
    u8 value;

    sum = 0;
    i = 0;
    do {
        value = sector[i];
        next = i + 1;
        sum += value * next;
        i = next;
    } while (i < 0x800);
    return sum;
}
