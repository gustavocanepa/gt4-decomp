#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

struct race__writeByteAt0x13CByIndexAt0x490Layout {
    char pad0[0x490];
    s32 activeIndex;
};

void race__writeByteAt0x13CByIndexAt0x490(void *records, s8 value) {
    M2C_FIELD(((((struct race__writeByteAt0x13CByIndexAt0x490Layout *)records)->activeIndex * 0x178) + records), s8 *, 0x13C) = value;
}
