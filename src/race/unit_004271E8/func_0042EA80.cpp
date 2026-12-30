#include "types.h"
union Key {
    u64 full;
    struct { u32 id, kind; } words;
};

struct Obj {
    char pad[0x2408];
    s32 flag;
};

extern "C" void *func_005A3008(const void *, const void *, s32, s32, s32 (*)(const void *, const void *));
extern "C" s32 func_0042EA58(const void *, const void *);

extern "C" s32 func_0042EA80(void *object, u64 key, u64 *table, s32 count) {
    Obj *self = (Obj *)object;
    // Preserve the complete table-tagged key for the 8-byte comparison.
    Key k;
    k.full = key;
    if (self->flag != 0)
        return 1;
    return func_005A3008(&k.full, table, count, 8, func_0042EA58) != 0;
}
