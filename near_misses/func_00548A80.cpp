/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 5 of 167 instructions differ. Not built, linked or counted.
 * See knowledge/00548A80-sector-cache.md for findings and reproduction. */
// Borrows the metadata and sector storage supplied to 00548A20; does not allocate it.
// Caller must supply positive capacity. Returned sector pointers are invalidated by reuse.
typedef unsigned int u32;
struct CacheEntry {
    u32 lastUse;
    u32 sector;
    unsigned char *data;
};
struct SectorCache {
    int capacity;
    int count;
    u32 clock; // Access serial, compared with unsigned subtraction across wraparound.
    CacheEntry *entries;
    unsigned char *buffers;
};
extern SectorCache D_0064C3D0;
extern "C" int func_00548640(unsigned char *, u32, int, int);

extern "C" unsigned char *func_00548A80(u32 sector, int mode) {
    SectorCache &cache = D_0064C3D0;
    CacheEntry *entries = cache.entries;
    CacheEntry *slot;
    int low = 0;
    int high = cache.count;
    const int originalCount = high;
    while (low < high) {
        int middle = (low + high) >> 1;
        slot = entries + middle;
        if (sector == slot->sector) {
            slot->lastUse = cache.clock++;
            return slot->data;
        }
        if (sector < slot->sector)
            high = middle;
        else
            low = middle + 1;
    }

    const int capacity = cache.capacity;
    // Restore the exclusive table bound after narrowing it during lookup.
    high = originalCount;
    // Keep the candidate key, access serial and borrowed buffer together.
    CacheEntry replacement;
    replacement.lastUse = cache.clock++;
    replacement.sector = sector;
    int last;
    int moveIndex;
    if (capacity != high) {
        replacement.data = cache.buffers + high * 0x800;
        last = high - 1;
    } else {
        u32 oldestAge = 0;
        moveIndex = 0;
        for (int i = 0; i < high; ++i) {
            u32 age = cache.clock - entries[i].lastUse;
            if (oldestAge < age) {
                oldestAge = age;
                moveIndex = i;
                replacement.data = entries[i].data;
            }
        }
        last = high - 2;
        --high;
        // These are the original bounds, including the penultimate-entry stop.
        for (; moveIndex < last; ++moveIndex)
            entries[moveIndex] = entries[moveIndex + 1];
    }

    int position = 0;
    for (; position < high; ++position) {
        if (replacement.sector < entries[position].sector)
            break;
    }
    slot = entries + position;
    for (moveIndex = last; moveIndex > position; --moveIndex)
        entries[moveIndex] = entries[moveIndex - 1];
    *slot = replacement;
    cache.count = ++high;
    // A failed read marks the slot invalid and leaves it available for early reuse.
    if (!func_00548640(slot->data, sector, 0x800, mode)) {
        slot->sector = (u32)-1;
        slot->lastUse = cache.clock + 1;
        return 0;
    }
    return slot->data;
}
