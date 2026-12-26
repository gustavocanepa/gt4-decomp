/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "disc_record.h"

extern char D_006C8420[];
extern "C" int func_00548E20(unsigned *, DirectoryRecord *, unsigned) throw();
extern "C" signed char *func_00548DA0(signed char *) throw();
extern "C" void func_005A6AB0(char *, const signed char *, unsigned);
extern "C" char *func_005A5DC8(char *, const char *);
extern "C" DirectoryRecord *func_00548FA8(signed char *, unsigned) throw();
extern "C" void func_00548A70() throw();
extern "C" void func_005485B0() throw();

// Resolve a disc path relative to the volume starting at base. The caller
// must leave room in name for each component, its separators and the final
// ";1" suffix. The result borrows the shared directory buffer of 00548FA8.
extern "C" DirectoryRecord *func_00549130(signed char *path, unsigned base, unsigned *volumeSize) throw() {
    char name[0x110];
    unsigned blocks;
    DirectoryRecord root;
    DirectoryRecord *entry;
    unsigned sector, relativeSector;
    int more;

    if (func_00548E20(&blocks, &root, base)) {
        READ_LE32(relativeSector, root, extent);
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

            entry = func_00548FA8((signed char *)name, sector);
            if (!entry)
                break;
            if (!more)
                return entry;
            if (!(entry->flags & 2))
                break;
            READ_LE32(relativeSector, *entry, extent);
            sector = relativeSector + base;
        }
    } else {
        func_00548A70();
    }
    // Only a failed lookup signals here.
    func_005485B0();
    return 0;
}
