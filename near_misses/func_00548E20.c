/* compiler: ee-gcc2.96-no-strict-aliasing */
/* D212 ruling: OPEN, owner policy question. With this text's two lwl/lwr asm marked
 * __asm__ volatile, the function MATCHES (97 of 97; work/r308/8e20_vol_EVIDENCE.c). The volatile only acts as a sched1/sched2 barrier that
 * keeps source order, which the rules reject as barrier pinning, so it is not used; this file
 * keeps the non-volatile form. */
/* NOT MATCHING: 2 of 97 instructions differ. Not part of the build.
 * D191 (ruling): the 0xFF (set terminator) case returns 0 (the earlier draft returned no value
 * from this int function, undefined behaviour, 12). Left (oracle certificate): two scheduler picks,
 * the *size store against the D_0086CD40 address in case 1.
 * The both-endian volume size is read with the same two-instruction unaligned load helper as
 * func_004B1C70 (lwl/lwr on the field address formed first) and stored with an aligned sw.
 * With the undefined-behaviour return the oracle listed 5 decisions (three of them registers);
 * the defined return removes the three register choices. */
/* Scans the ISO 9660 volume descriptors from sector base+16: returns the volume size and the
 * root directory record of the primary descriptor (type 1), 0 on a bad or missing descriptor. */
typedef struct DirRecord { unsigned char b[0x22]; } DirRecord;
typedef struct VolumeDescriptor {
    unsigned char type;
    unsigned char id[5];
    unsigned char pad6[0x50 - 6];
    unsigned char volumeSize[8];
    unsigned char pad58[0x9C - 0x58];
    DirRecord root;
} VolumeDescriptor;
void *memcpy(void *, const void *, unsigned int);
typedef struct { int v __attribute__((packed)); } U32;
extern unsigned char D_006C83D8[];
extern int D_0086CD40;
extern int D_0086CD44;
extern VolumeDescriptor *func_00548A80(int sector, int flags);
extern int func_00594470(const unsigned char *a, const unsigned char *b, int n);
extern int func_00548D20(VolumeDescriptor *desc);
extern void func_005485D8(int a, int b);

static inline unsigned int load_u32(const unsigned char *p)
{
    unsigned int v;
    __asm__("lwl %0, %1" : "=r"(v) : "m"(p[3]));
    __asm__("lwr %0, %1" : "+r"(v) : "m"(p[0]));
    return v;
}

int func_00548E20(int *size, DirRecord *root, int base) {
    int sector;
    VolumeDescriptor *p;
    for (sector = base + 16;; sector++) {
        p = func_00548A80(sector, 0);
        if (p == 0)
            return 0;
        if (func_00594470(p->id, D_006C83D8, 5) != 0)
            return 0;
        switch (p->type) {
        case 0:
        case 2:
        case 3:
            continue;
        case 1:
            *size = load_u32(p->volumeSize);
            *root = p->root;
            D_0086CD40 = sector;
            D_0086CD44 = func_00548D20(p);
            if (base == 0)
                func_005485D8(D_0086CD40, D_0086CD44);
            return 1;
        case 0xFF:
            return 0;
        default:
            return 0;
        }
    }
}
