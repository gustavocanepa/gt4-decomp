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
    struct {                        /* the low word as func_001CFD50 fills it and func_001CD900 reads it */
        unsigned int field0 : 9;    /* from func_00448368 */
        unsigned int field9 : 6;
        unsigned int field15 : 8;
        unsigned int field23 : 1;
        unsigned int field24 : 1;
    } info;

    FileKey() {}
    FileKey(long high, unsigned int low) { value = (high << 32) | low; }

    int getField0() const { return info.field0; }
    int getField9() const { return info.field9; }
    int getField15() const { return info.field15; }
    int getField24() const { return info.field24; }
    int slot() const { return (int)(value >> 32) & 0x1FFFF; }
};

typedef char FileKey_size_check[sizeof(FileKey) == 8 ? 1 : -1];

#endif


extern "C" FileKey func_001CBEB0(const char *name);

/* The key encoded in the file's name. */
extern "C" FileKey func_001CD840(char *self) {
    return func_001CBEB0(self + 0x24);
}
