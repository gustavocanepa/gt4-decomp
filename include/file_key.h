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
    struct Settings {               /* the low word as func_001CFD50 fills it and func_001CD900 reads it */
        unsigned int field0 : 9;    /* from func_00448368 */
        unsigned int field9 : 6;
        unsigned int field15 : 8;
        unsigned int field23 : 1;
        unsigned int field24 : 1;

        int getField0() const { return field0; }
        int getField9() const { return field9; }
        int getField15() const { return field15; }
        int getField24() const { return field24; }
    } settings;

    FileKey() {}
    explicit FileKey(long bits) : value(bits) {}
    FileKey(long high, unsigned int low) { value = ((unsigned long)high << 32) | low; }

    int slot() const { return (int)(value >> 32) & 0x1FFFF; }
};

typedef char FileKey_size_check[sizeof(FileKey) == 8 ? 1 : -1];

class Device;

extern "C" {
FileKey func_001CBEB0(const char *name);                        /* decodes a file name */
FileKey func_001CD840(void *file);                              /* the key in the file's name */
void func_001CD8A0(FileKey key, int kind, char *out);           /* builds the file name */
int func_001CD5F8(void *file, Device *device, FileKey *key);    /* picks a free slot number */
}

#endif
