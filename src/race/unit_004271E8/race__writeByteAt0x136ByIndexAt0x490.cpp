#include "types.h"

struct Obj {
    char pad[0x490];
    s32 activeIndex;
};

extern "C" void race__writeByteAt0x136ByIndexAt0x490(Obj *records, s8 value) {
    *(s8 *)((char *)records + records->activeIndex * 0x178 + 0x136) = value;
}
