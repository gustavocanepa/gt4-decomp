/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "disc_record.h"

// Exercise the actual shipped macro, not a copy of its constraints.
extern "C" unsigned shipped(DirectoryRecord *rec, unsigned char byte) {
    unsigned a, b;
    unsigned char *dst = rec->dataLength.bytes;
    READ_LE32(a, *rec, dataLength);
    dst[2] = byte;
    READ_LE32(b, *rec, dataLength);
    return a ^ b;
}
#undef READ_LE32

#define READ_LE32(record, field, cursor, word) { \
    (cursor) = &(record).field; \
    asm QUAL("lwl %0, %1" : "=r"(word) : "m"((cursor)->bytes[3]) EXTRA); \
    asm QUAL("lwr %0, 0(%1)" : "=r"(word) : "r"(cursor), "0"(word), "m"(record)); \
}

// Use the same +10 field twice around a write through its byte view.
#define TEST(name) \
extern "C" unsigned name(DirectoryRecord *rec, unsigned char byte) { \
    unsigned a, b; \
    const LittleEndian32 *cursor; \
    unsigned char *dst = rec->dataLength.bytes; \
    READ_LE32(*rec, dataLength, cursor, a); \
    dst[2] = byte; \
    READ_LE32(*rec, dataLength, cursor, b); \
    return a ^ b; \
}
#define QUAL
#define EXTRA
TEST(narrow)
#undef EXTRA
#define EXTRA , "m"(*(cursor))
TEST(complete)
#undef EXTRA
#define EXTRA
#undef QUAL
#define QUAL volatile
TEST(observable)
