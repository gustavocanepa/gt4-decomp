/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Looks up a disc path and gives its first sector and its length in bytes. Returns 0, with both
   set to 0, if it is not found. */
#include "disc_record.h"

struct FileRange {
    unsigned sector;
    unsigned bytes;
};

extern "C" DirectoryRecord *func_00549130(signed char *path, unsigned base,
                                          unsigned *volumeSize) throw();

extern "C" int func_00549258(signed char *path, FileRange *out, unsigned base) {
    out->sector = 0;
    out->bytes = 0;
    const DirectoryRecord *entry = func_00549130(path, base, 0);
    if (!entry)
        return 0;

    // The entry borrows the directory buffer. Only the extent is relative
    // to the volume base. The file length is already in bytes.
    unsigned word;
    READ_LE32(word, *entry, extent);
    out->sector = word + base;
    READ_LE32(word, *entry, dataLength);
    out->bytes = word;
    return 1;
}
