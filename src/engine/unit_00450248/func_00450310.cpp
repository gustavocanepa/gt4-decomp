/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned short u16;
typedef unsigned int u32;

/* Loaded asset file. Every pointer is saved as an address relative to where the file was when it
   was saved (self); once the file is in memory each non-null pointer moves by the distance
   between the new address and the saved one. The files it holds, one at sub and one per list28
   entry, are then relocated by their own functions. A null file is ignored. */
struct Pair { int unk0, unk4; u32 p8, pC; };
struct RelocAssetContainer {
    int unk0;
    RelocAssetContainer *self;
    u32 p8;
    int unkC;
    u16 count10;
    u16 unk12;
    u16 count14;
    u16 count16;
    u32 list18;     /* u32[count10] */
    u32 sub;        /* relocated by func_00498B28 */
    u32 p20;
    u32 list24;     /* Pair[count14] */
    u32 list28;     /* u32[count16], each relocated by func_00498AE0 */
};

struct RelocAsset;
struct RelocAssetTable;
extern "C" RelocAsset *func_00498B28(RelocAsset *f);
extern "C" RelocAssetTable *func_00498AE0(RelocAssetTable *t);

#define RELOC(x, base) do { (x) += (base); } while (0)
#define RELOC_NZ(x, base) do { if (x) (x) += (base); } while (0)

extern "C" void func_00450310(RelocAssetContainer *f) {
    if (f == 0) return;
    int d = (char *)f - (char *)f->self;
    f->self = f;
    RELOC_NZ(f->p8, d);
    if (f->list18) {
        RELOC(f->list18, d);
        for (int i = 0; i < f->count10; i++)
            RELOC_NZ(((u32 *)f->list18)[i], d);
    }
    if (f->sub) {
        RELOC(f->sub, d);
        func_00498B28((RelocAsset *)f->sub);
    }
    RELOC_NZ(f->p20, d);
    if (f->list24) {
        RELOC(f->list24, d);
        for (int i = 0; i < f->count14; i++) {
            RELOC_NZ(((Pair *)f->list24)[i].p8, d);
            RELOC_NZ(((Pair *)f->list24)[i].pC, d);
        }
    }
    if (f->list28) {
        RELOC(f->list28, d);
        for (int i = 0; i < f->count16; i++) {
            if (((u32 *)f->list28)[i]) {
                RELOC(((u32 *)f->list28)[i], d);
                func_00498AE0(((RelocAssetTable **)f->list28)[i]);
            }
        }
    }
}
