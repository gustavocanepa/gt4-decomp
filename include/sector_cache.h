#ifndef GT4_SECTOR_CACHE_H
#define GT4_SECTOR_CACHE_H

/* The cache of disc sectors behind the volume scan (func_00548E20) and the directory search
 * (func_00548FA8). Names are inferred; the layout follows func_00548A20 and func_00548A80. */

struct SectorCacheEntry {
    unsigned int lastUse;       /* the cache's clock at the last use */
    unsigned int sector;
    unsigned char *data;        /* one 0x800-byte sector */
};

struct SectorCache {
    int capacity;
    int count;
    unsigned int clock;         /* one step per use; never reset */
    SectorCacheEntry *entries;  /* sorted by sector */
    unsigned char *buffers;
};
typedef char SectorCacheEntrySizeCheck[sizeof(SectorCacheEntry) == 0xC ? 1 : -1];
typedef char SectorCacheSizeCheck[sizeof(SectorCache) == 0x14 ? 1 : -1];

extern SectorCache D_0064C3D0;

extern "C" {
/* Sets the cache up in the given memory, which the cache borrows and never frees. It must hold at
 * least one entry with its sector; func_004B15B8, the only caller, gives room for 6. */
void func_00548A20(void *memory, int size);
/* The data of a sector, read from the disc if it is not cached; 0 when the read fails. It points
 * into the cache, so a later call can overwrite it. */
unsigned char *func_00548A80(unsigned int sector, int mode) throw();
/* Reads bytes from a sector on and returns the status. */
int func_00548640(void *buffer, unsigned int sector, unsigned int bytes, int mode);
}

#endif
