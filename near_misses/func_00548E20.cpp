/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 97 instructions differ (reported by contributor). Not part of the build. */
/* Scans the ISO9660 volume descriptors starting at sector base + 16. Each sector is read with
   func_00548A80 and must carry the "CD001" identifier (D_006C83D8, compared by func_00594470).
   Boot, supplementary and partition descriptors are skipped. On the primary volume descriptor the
   volume space size (little-endian half, read unaligned) and the root directory record are copied
   out, the sector and the descriptor's checksum (func_00548D20) are stored in D_0086CD40/D_0086CD44
   and, for base 0, passed on to func_005485D8; returns 1. The set terminator, an unknown type, a
   failed read or a bad identifier return 0. */
struct LittleEndian32 { unsigned char bytes[4]; };

// Same directory record as 00549130, which reads the root record copied here.
struct DirectoryRecord {
    unsigned char length, extendedAttributeLength;
    LittleEndian32 extent;
    unsigned char pad06[19];
    unsigned char flags;
    unsigned char pad1A[8];
};

struct VolumeDescriptor {
    unsigned char type;
    char id[5];
    char pad06[0x4A];
    LittleEndian32 volumeSpaceSize;
    unsigned char volumeSpaceSizeBE[4];
    char pad58[0x44];
    DirectoryRecord root;
};

extern "C" VolumeDescriptor *func_00548A80(unsigned sector, int mode);
extern "C" int func_00594470(const char *a, const char *b, int n);
extern "C" int func_00548D20(VolumeDescriptor *pvd);
extern "C" void func_005485D8(unsigned sector, int sum);
extern "C" const char D_006C83D8[];
extern "C" unsigned D_0086CD40;
extern "C" int D_0086CD44;

// Reads the little-endian half of a both-endian field, which can start on any byte.
#define READ_LE32(value, field) { \
    const LittleEndian32 *p = &(field); \
    asm("lwl %0, %1" : "=r"(value) : "m"(p->bytes[3]), "m"(*p)); \
    asm("lwr %0, 0(%1)" : "=r"(value) : "r"(p), "0"(value), "m"(*p)); \
}

extern "C" int func_00548E20(unsigned *size, DirectoryRecord *root, unsigned base)
{
    unsigned sector;
    VolumeDescriptor *vd;
    for (sector = base + 16;; sector++) {
        vd = func_00548A80(sector, 0);
        if (vd == 0) return 0;
        if (func_00594470(vd->id, D_006C83D8, 5)) return 0;
        switch (vd->type) {
        case 0: case 2: case 3: // boot record, supplementary, partition
            continue;
        case 1: { // primary volume descriptor
            unsigned blocks;
            READ_LE32(blocks, vd->volumeSpaceSize);
            *size = blocks;
            *root = vd->root;
            D_0086CD40 = sector;
            D_0086CD44 = func_00548D20(vd);
            if (base == 0) func_005485D8(D_0086CD40, D_0086CD44);
            return 1;
        }
        case 0xFF: // set terminator: no primary descriptor
            return 0;
        default:
            return 0;
        }
    }
}
