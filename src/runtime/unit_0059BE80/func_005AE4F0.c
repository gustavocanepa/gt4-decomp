/* compiler: ee-gcc2.9-as296 */
#define DCACHE_LOAD_TAG 0x10 /* copies the tag of an indexed line to TagLo */
#define DCACHE_WRITEBACK_INVALIDATE 0x14

#define SYNC() __asm__ volatile("sync.l")
/* One cache instruction on the line that `index` selects; offset 0 or 1 is the way. */
#define CACHE(operation, way, index) __asm__ volatile("cache %0, %1(%2)" : : "i"(operation), "i"(way), "r"(index))

/* CP0 register 28: the tag the last DCACHE_LOAD_TAG read. */
static __inline__ unsigned int readTagLo(void)
{
    unsigned int tag;
    __asm__ volatile("mfc0 %0, $28" : "=r"(tag));
    return tag;
}

/* Writes back and invalidates the data cache lines whose address lies in start..end, both
 * ends included. Goes through all 64 indexes of both ways and compares the address in each line's tag.
 * The valid bit isn't looked at. The caller passes line addresses and keeps interrupts off
 * (func_005AE598). func_005AE630 is the same without the write-back. */
void func_005AE4F0(unsigned int start, unsigned int end)
{
    int index;

    for (index = 0; index < 0x1000; index += 0x40) {
        unsigned int address;

        SYNC();
        CACHE(DCACHE_LOAD_TAG, 0, index);
        SYNC();
        address = (readTagLo() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            SYNC();
            CACHE(DCACHE_WRITEBACK_INVALIDATE, 0, index);
            SYNC();
        }

        SYNC();
        CACHE(DCACHE_LOAD_TAG, 1, index);
        SYNC();
        address = (readTagLo() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            SYNC();
            CACHE(DCACHE_WRITEBACK_INVALIDATE, 1, index);
            SYNC();
        }
        SYNC();
    }
}
