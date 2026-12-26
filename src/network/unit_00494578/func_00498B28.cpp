/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned short u16;
typedef unsigned int u32;

/* Loaded asset file. Every pointer is saved as an address relative to where the file was when it
   was saved (self); once the file is in memory each non-null pointer moves by the distance
   between the new address and the saved one. Returns the file. As in the original code, sub's own
   item list is reached through sub's address from before the move. */
struct Entry { u32 ptr; int unk4, unk8; };
struct Sub { u16 count; char pad2[0xA]; u32 items; };
struct Anim;
struct RelocAsset {
    int unk0;
    RelocAsset *self;
    u32 p8;
    char padC[0xA];
    u16 count;
    u32 p18;
    u32 entries;    /* Entry[count] */
    u32 table;      /* a count word, then that many pointers */
    u32 anim;       /* Anim, whose own pointers func_00499418 relocates */
    u32 sub;        /* Sub */
};

extern "C" void func_00499418(Anim *a, int base);

#define RELOC(x, base) do { (x) += (base); } while (0)
#define RELOC_NZ(x, base) do { if (x) (x) += (base); } while (0)

extern "C" RelocAsset *func_00498B28(RelocAsset *p) {
    int d = (char *)p - (char *)p->self;
    if (d == 0) return p;
    p->self = p;
    RELOC_NZ(p->p8, d);
    RELOC_NZ(p->p18, d);
    if (p->entries) {
        RELOC(p->entries, d);
        for (int i = 0; i < p->count; i++)
            RELOC(((Entry *)p->entries)[i].ptr, d);
    }
    if (p->table) {
        RELOC(p->table, d);
        u32 *q = (u32 *)p->table;
        int n = *q++;
        while (n--) {
            RELOC_NZ(*q, d);
            q++;
        }
    }
    if (p->anim) {
        RELOC(p->anim, d);
        func_00499418((Anim *)p->anim, d);
    }
    Sub *s = (Sub *)p->sub;
    if (s) {
        RELOC(p->sub, d);
        if (s->items) {
            RELOC(s->items, d);
            for (int i = 0; i < s->count; i++)
                RELOC_NZ(((u32 *)s->items)[i], d);
        }
    }
    return p;
}
