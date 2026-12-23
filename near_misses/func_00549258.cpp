/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 3 of 28 instructions differ. See knowledge/00549258/README.md. */
/* D100 policy ruling: READ_LE32 expands to four inline asm statements in this function (two per read), over the limit of two; the asm-free form (packed LittleEndian32 { unsigned value; } fields read directly) is 10 of 28 (the rules count that figure). */
// Prefix of the variable-length directory record returned by 00549130.
// Each numeric field is stored little-endian first, then big-endian.
struct LittleEndian32 { unsigned char bytes[4]; };
struct DirectoryRecord {
    unsigned char length, extendedAttributeLength;
    LittleEndian32 extent;
    unsigned char extentBE[4];
    LittleEndian32 dataLength;
    unsigned char dataLengthBE[4];
};

struct FileRange {
    unsigned sector;
    unsigned bytes;
};

extern "C" DirectoryRecord *func_00549130(signed char *path, unsigned base,
                                          unsigned *volumeSize) throw();

// Fields can start on any byte. Both loads can consume several bytes.
// Name the whole field for the high load and the enclosing record
// for the low load. Pass a record lvalue without side effects.
#define READ_LE32(record, field, cursor, word) { \
    (cursor) = &(record).field; \
    asm("lwl %0, %1" : "=r"(word) : "m"((cursor)->bytes[3]), "m"(*(cursor))); \
    asm("lwr %0, 0(%1)" : "=r"(word) : "r"(cursor), "0"(word), "m"(record)); \
}

extern "C" int func_00549258(signed char *path, FileRange *out, unsigned base) {
    out->sector = 0;
    out->bytes = 0;
    const DirectoryRecord *entry = func_00549130(path, base, 0);
    if (!entry)
        return 0;

    // The entry borrows the directory buffer. Only the extent is relative
    // to the volume base. The file length is already in bytes.
    unsigned word;
    const LittleEndian32 *cursor;
    READ_LE32(*entry, extent, cursor, word);
    out->sector = word + base;
    READ_LE32(*entry, dataLength, cursor, word);
    out->bytes = word;
    return 1;
}
