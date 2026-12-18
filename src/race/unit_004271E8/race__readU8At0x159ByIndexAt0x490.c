#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

struct race__readU8At0x159ByIndexAt0x490Layout {
    char pad0[0x490];
    s32 activeIndex;
};

u8 race__readU8At0x159ByIndexAt0x490(void *records) {
    return M2C_FIELD(((((struct race__readU8At0x159ByIndexAt0x490Layout *)records)->activeIndex * 0x178) + records), u8 *, 0x159);
}
