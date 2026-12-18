#include "types.h"

struct IndexedRecord {
    char pad[0x155];
    u8 unk155;
};

struct Obj {
    char pad[0x490];
    s32 activeIndex;
};

extern "C" void race__writeByteAt0x155ByIndexAt0x490(struct Obj *records, u8 value) {
    ((IndexedRecord *)((char *)records + records->activeIndex * 0x178))->unk155 = value;
}
