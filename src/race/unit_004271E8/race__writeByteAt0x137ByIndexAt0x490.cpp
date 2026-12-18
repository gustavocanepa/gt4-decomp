#include "types.h"

struct IndexedRecord {
    char pad[0x137];
    u8 unk137;
};

struct Obj {
    char pad[0x490];
    s32 activeIndex;
};

extern "C" void race__writeByteAt0x137ByIndexAt0x490(struct Obj *records, u8 value) {
    ((IndexedRecord *)((char *)records + records->activeIndex * 0x178))->unk137 = value;
}
