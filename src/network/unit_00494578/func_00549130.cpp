/* compiler: ee-gcc2.96-no-strict-aliasing */
// Directory record prefix copied by 00548E20. Only the little-endian extent
// and directory bit are needed for traversal.
struct DirectoryRecord {
    unsigned char length, extendedAttributeLength;
    unsigned char extent[4];
    unsigned char pad06[19];
    unsigned char flags;
    unsigned char pad1A[8];
};

extern char D_006C8420[];
extern "C" int func_00548E20(unsigned *, DirectoryRecord *, unsigned) throw();
extern "C" signed char *func_00548DA0(signed char *) throw();
extern "C" void func_005A6AB0(char *, const signed char *, unsigned);
extern "C" char *func_005A5DC8(char *, const char *);
extern "C" DirectoryRecord *func_00548FA8(char *, unsigned) throw();
extern "C" void func_00548A70() throw();
extern "C" void func_005485B0() throw();

// The extent starts at +2, with no alignment guarantee. A packed word
// would use a single base for both halves. The second load merges with
// the first and reads through a register, so declare the record it reads
// as a memory input. Pass a record lvalue without side effects.
#define READ_EXTENT(value, record) { \
    const unsigned char *p = (record).extent; \
    asm("lwl %0, %1" : "=r"(value) : "m"(p[3])); \
    asm("lwr %0, 0(%1)" : "=r"(value) : "r"(p), "0"(value), "m"(record)); \
}

// Resolve a disc path relative to the volume starting at base. The caller
// must leave room in name for each component, its separators and the final
// ";1" suffix. The result borrows the shared directory buffer of 00548FA8.
extern "C" DirectoryRecord *func_00549130(signed char *path, unsigned base, unsigned *volumeSize) {
    char name[0x110];
    unsigned blocks;
    DirectoryRecord root;
    DirectoryRecord *entry;
    unsigned sector, relativeSector;
    int more;

    if (func_00548E20(&blocks, &root, base)) {
        READ_EXTENT(relativeSector, root);
        sector = relativeSector + base;
        if (volumeSize)
            *volumeSize = blocks;

        for (;;) {
            signed char *next = func_00548DA0(path);
            int length = next - path;
            more = *next != 0;
            func_005A6AB0(name, path, length);
            path = next;
            name[length] = 0;
            if (!more)
                func_005A5DC8(name, D_006C8420);

            entry = func_00548FA8(name, sector);
            if (!entry)
                break;
            if (!more)
                return entry;
            if (!(entry->flags & 2))
                break;
            READ_EXTENT(relativeSector, *entry);
            sector = relativeSector + base;
        }
    } else {
        func_00548A70();
    }
    // Only a failed lookup signals here.
    func_005485B0();
    return 0;
}
