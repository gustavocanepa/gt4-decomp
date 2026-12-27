#include "sector_cache.h"

/* The entries come first, then the sector buffers on a 64-byte boundary. */
void func_00548A20(void *memory, int size)
{
    SectorCache *cache = &D_0064C3D0;
    unsigned int n;

    cache->count = 0;
    n = (unsigned int)(size - 0x40) / (sizeof(SectorCacheEntry) + 0x800);
    cache->entries = (SectorCacheEntry *)memory;
    cache->capacity = n;
    cache->buffers = (unsigned char *)(((int)memory + (int)(n * sizeof(SectorCacheEntry)) + 0x3F) & ~0x3F);
}
