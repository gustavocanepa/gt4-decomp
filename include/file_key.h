#ifndef GT4_FILE_KEY_H
#define GT4_FILE_KEY_H

/* The 64-bit key encoded in the name of a GT4 memory-card file (seven 6-bit characters, see
 * func_001CBDC8 and func_001CBE60). Bits 32..48 are the save slot number; what the low word holds
 * depends on the kind of file (func_001D0478 keeps a flag in bit 0 and random bits above it,
 * func_001CD900 reads several small fields). All names are inferred. */
union FileKey {
    long value;
    struct {
        unsigned long flag : 1;
        unsigned long low : 31;
        unsigned long slot : 17;
        unsigned long rest : 15;
    } part;

    FileKey() {}
    FileKey(long high, unsigned int low) { value = (high << 32) | low; }

    int slot() const { return (int)(value >> 32) & 0x1FFFF; }
};

typedef char FileKey_size_check[sizeof(FileKey) == 8 ? 1 : -1];

#endif
