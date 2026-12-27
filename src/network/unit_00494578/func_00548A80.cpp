/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "sector_cache.h"

/* Finds a sector in the cache, or reads it in. A new sector takes the next free buffer, or, when the
 * cache is full, the buffer of the entry unused for longest. The returned data stays valid until its
 * entry is reused. A failed read returns 0 and leaves the entry marked invalid.
 *
 * The capacity must be positive: a full cache takes its buffer from an existing entry, and
 * `added.data` is set only when an entry has a nonzero age. Only an entry whose read has just failed
 * has age 0, so the game's capacity of 6 always leaves one to reuse.
 *
 * With a full cache the loop that closes the gap stops one entry early (at count - 2), and the loop
 * that opens a new one starts there; both are as in the original. */
unsigned char *func_00548A80(unsigned int sector, int mode) throw()
{
    SectorCache &cache = D_0064C3D0;
    SectorCacheEntry *entries = cache.entries;
    SectorCacheEntry *slot;
    int low = 0;
    int high = cache.count;
    int n; /* the middle of the search, then the capacity */
    while (low < high) {
        n = (low + high) >> 1;
        slot = entries + n;
        if (sector == slot->sector) {
            slot->lastUse = cache.clock++;
            return slot->data;
        }
        if (sector < slot->sector)
            high = n;
        else
            low = n + 1;
    }

    n = cache.capacity;
    high = cache.count;
    SectorCacheEntry added;
    added.lastUse = cache.clock++;
    added.sector = sector;
    int last;
    int i;
    if (n != high) {
        added.data = cache.buffers + high * 0x800;
        last = high - 1;
    } else {
        unsigned int oldestAge = 0;
        i = 0;
        for (int j = 0; j < high; ++j) {
            unsigned int age = cache.clock - entries[j].lastUse;
            if (oldestAge < age) {
                oldestAge = age;
                i = j;
                added.data = entries[j].data;
            }
        }
        last = high - 2;
        --high;
        for (; i < last; ++i)
            entries[i] = entries[i + 1];
    }

    int position = 0;
    for (; position < high; ++position) {
        if (added.sector < entries[position].sector)
            break;
    }
    slot = entries + position;
    for (i = last; i > position; --i)
        entries[i] = entries[i - 1];
    *slot = added;
    cache.count = ++high;
    if (!func_00548640(slot->data, sector, 0x800, mode)) {
        slot->sector = (unsigned int)-1;
        slot->lastUse = cache.clock + 1;
        return 0;
    }
    return slot->data;
}
