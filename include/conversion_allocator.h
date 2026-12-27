#ifndef GT4_CONVERSION_ALLOCATOR_H
#define GT4_CONVERSION_ALLOCATOR_H

/* The allocator occupies the observed 0x10..0x23 prefix of the conversion context.
 * The dictionary pointer at 0x24 is also used by the query routines. */
typedef struct PoolEntry {
    unsigned short index, size, prev, next;
} PoolEntry;
typedef char PoolEntrySizeCheck[sizeof(PoolEntry) == 8 ? 1 : -1];

struct ConversionDictionary;

/* Known prefix; the complete object has additional fields used by other functions. */
typedef struct ConversionContext {
    char pad0[0x10];
    PoolEntry *entries;
    unsigned short *freeCount;
    unsigned char *initialized;
    unsigned short *maxUsed;
    unsigned short *lastIndex;
    struct ConversionDictionary *dictionary; /* conversion_dictionary.h */
} ConversionContext;

#ifdef __cplusplus
extern "C" {
#endif
/* Allocation API accepts the opaque conversion-context handle and returns a raw block. */
void *func_004C8C20(void *context, int size);
void func_004C8C38(void *context, void *block);
void func_004C2030(void *context, void *block);
void func_004C3A48(void *context);
#ifdef __cplusplus
}
#endif

#endif
