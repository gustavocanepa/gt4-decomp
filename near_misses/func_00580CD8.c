/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 4 of 186 instructions differ. Not part of the build. */
/* D330 ruling: the strict clean form is 156 of 186 (work/r426/clean_00580CD8_156.c): volatile only on
 * the flags the matched libcdvd siblings declare volatile (EE0, EE8, EEC, EF8). This text also marks
 * D_00655EE4 and D_00655F08 volatile (no matched precedent) and is not the clean form. */
/* D92 policy audit: without volatile on the CD client globals D_00655EE0-D_00655F08 (rejected constructs) the draft is 157 of 186 (the rules count that figure; D197: the 137 once recorded
 * under ee-gcc2.9-O1 is a row-alignment artifact, its frame is 0x90 against retail 0xB0). */
/* sceCdInit: binds the CD/DVD init RPC server (0x80000592), sends the init mode and
 * reads back the IOP module versions; mode 5 shuts the client side down. */
typedef struct { char pad[0x24]; int f24; } Dev;
extern Dev D_00874FA8;
extern int D_00875000;
extern int D_006570C0[4];
extern volatile int D_00655EE4, D_00655F08, D_00655EE8, D_00655EEC, D_00655EE0;
extern int D_00655ED0, D_00655EF8, D_00655EFC, D_00655F04, D_00655F0C, D_00655F10;
extern int D_00655F14, D_00655F18, D_00655F1C;
extern char D_006CE138[], D_006CE158[];
extern int func_00580A60(int);
extern void func_005801D8(void);
extern void func_005802C0(void);
extern void func_00580438(void);
extern void func_005B0750(const char *, ...);
extern void func_005B0F78(void *, int);
extern void func_005B1028(int);
extern int func_005B17D0(void *, int, int);
extern int func_005B19B0(void *, int, int, void *, int, void *, int, void *, void *);

#define UNCACHED(p) ((int *)((unsigned int)(p) | 0x20000000))

int func_00580CD8(int mode) {
    int i, r, ret;
    int v1, v2, v3;
    int *reply;
    if (func_00580A60(1)) return 0;
    func_005B1028(0);
    D_00655EE4 = 1;
    D_00655F08 = -1;
    D_00655F0C = -1;
    D_00655EFC = -1;
    D_00655F14 = -1;
    D_00655F10 = -1;
    D_00655EF8 = 0;
    D_00655F1C++;
    D_00655F18 = -1;
    for (;;) {
        r = func_005B17D0(&D_00874FA8, 0x80000592, 0);
        if (r < 0) {
            if (D_00655ED0 > 0) func_005B0750(D_006CE138, r, D_00655F1C);
            for (i = 0x100000; i != -1; i--) ;
            continue;
        }
        if (D_00874FA8.f24 != 0) {
            D_00875000 = mode;
            D_00655F18 = 0;
            func_005B0F78(&D_00875000, 4);
            reply = D_006570C0;
            if (func_005B19B0(&D_00874FA8, 0, 0, &D_00875000, 4, reply, 0x10, 0, 0) < 0) {
            D_00655EE4 = 0;
            return 0;
        }
        goto done;
        }
        for (i = 0x100000; i != -1; i--) ;
    }
done:
    v1 = *UNCACHED(&reply[1]);
    v2 = *UNCACHED(&reply[2]);
    v3 = *UNCACHED(&reply[3]);
    ret = 1;
    if (v3 != 0xFF) {
        if (v3 == 0xFE) {
            D_00655ED0 = 1;
        } else if (v1 / 256 < 2 || v2 / 256 < 2) {
            ret = 2;
        }
    }
    D_00655EE4 = 0;
    switch (mode) {
    case 5:
        if (D_00655ED0 > 0) func_005B0750(D_006CE158);
        func_005802C0();
        D_00655EE8 = -1;
        D_00655EEC = -1;
        D_00655EE0 = -1;
        D_00655F04 = 0;
        break;
    case 0:
    case 1:
    default:
        func_005801D8();
        func_00580438();
        D_00655F04 = 1;
        break;
    }
    return ret;
}
