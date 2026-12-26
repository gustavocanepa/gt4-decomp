/* compiler: ee-gcc2.96-no-strict-aliasing */
struct LittleEndian32 { unsigned char bytes[4]; };
struct DirectoryRecord {
    unsigned char length, extendedAttributeLength;
    LittleEndian32 extent;
    unsigned char extentBE[4];
    LittleEndian32 dataLength;
    unsigned char dataLengthBE[4];
    unsigned char tail[16];
};

typedef char CheckRecordSize[sizeof(DirectoryRecord)==34 ? 1 : -1];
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

// The macro of include/disc_record.h: volatile, and both loads name the whole field.
#undef READ_LE32
#define READ_LE32(record, field, cursor, word) { \
    (cursor) = &(record).field; \
    asm volatile("lwl %0, 3+%1" : "=r"(word) : "m"((record).field)); \
    asm volatile("lwr %0, %1" : "=r"(word) : "m"(*(cursor)), "0"(word)); \
}
TEST(shipped)
