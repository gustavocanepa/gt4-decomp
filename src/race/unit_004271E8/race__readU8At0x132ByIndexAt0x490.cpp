#include "types.h"

struct Obj {
    char pad[0x490];
    s32 activeIndex;
};

extern "C" u8 race__readU8At0x132ByIndexAt0x490(Obj *records) {
    return *((u8 *)((char *)records + records->activeIndex * 0x178) + 0x132);
}
