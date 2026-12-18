#include "types.h"

struct ConversionEntry {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *);
};

struct ArgumentObject {
    char pad0[4];
    ConversionEntry *vtbl;
};

struct ArgumentHandle {
    ArgumentObject *obj;
};

extern "C" void hInt__initHandleFromCast(s32 *buf);
extern "C" void adhoc__writeWordAt0x10_002FE258(s32 arg0, s32 arg1);
extern "C" void HInt__dtor(s32 *buf, s32 arg1);

extern "C" void int__script_init(s32 returnSlot, s32 receiver, s32 argc, ArgumentHandle *argv) {
    s32 handle[4];
    s32 integer;
    ArgumentObject *obj;
    ConversionEntry *entry;
    s32 converted;

    if (argc == 1) {
        hInt__initHandleFromCast(handle);
        integer = handle[0];
        obj = argv->obj;
        entry = obj->vtbl + 11;
        converted = entry->fn((char *)obj + entry->delta);
        adhoc__writeWordAt0x10_002FE258(integer, converted);
        HInt__dtor(handle, 2);
    }
}
