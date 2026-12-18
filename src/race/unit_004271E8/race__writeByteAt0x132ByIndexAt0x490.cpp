#include "types.h"

struct IndexedRecord {
    char pad[0x132];
    u8 unk132;
};

struct Obj {
    char pad[0x490];
    s32 activeIndex;
};

extern "C" void race__writeByteAt0x132ByIndexAt0x490(struct Obj *records, u8 value) {
    ((IndexedRecord *)((char *)records + records->activeIndex * 0x178))->unk132 = value;
}
