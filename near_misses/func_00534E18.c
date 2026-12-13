/* compiler: ee-gcc2.96-as2004 */
/* NOT MATCHING: 6 of 126 instructions differ. Not part of the build. */
/*
 * Opens a connection for an address: the API object (D_0064B4B0) builds a 16-byte key from the
 * address and rejects a null one (func_00536308); on first use the service (D_0064B4A8) is
 * initialised with func_00536078 as callback and the 256-entry table at D_00868848 is cleared;
 * then the table is scanned for a free slot and the next sequence number among entries with the
 * same key; the slot is filled and opened, and on success marked 2 and passed to func_0053A878.
 * Returns 0, or 0x10 / 0x17 / 8 or the func_00535780 status.
 *
 * What decides the shape (see the 2026-10-24 opus-solo notes in attempts.jsonl): C, not C++
 * (&init recomputed per call); Key8 is a 4-aligned long long passed by value (ldl/ldr); the key
 * local is a volatile Key8 plus two ints at sp+0, Init is a single pointer at sp+0x10 and
 * opened sits at sp+0x14 (frame 0x60); Entry.used is volatile; open() takes the key as a
 * struct of two ints; the loop index is unsigned (a signed one is reversed by loop.c).
 *
 * Left (6 rows): in the scan loop the lbu of e->used takes $a1 and the key loads are issued
 * before the movz; retail has lbu $a0; movz; ld $a0 (the volatile key load, tied to $a0, issued
 * after the movz).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long Key8 __attribute__((aligned(4)));
typedef struct KeyW { int w[2]; } KeyW;
typedef struct Key16 { volatile Key8 id; int extra[2]; } Key16;
typedef struct Init { void *fn; } Init;
typedef struct Entry { volatile u8 used; char pad1[3]; Key8 key; u32 count; char f10[0xC]; int arg; } Entry;
typedef struct Api {
    char pad0[0x70];
    int (*isNull)(Key8);
    int (*same)(Key8, Key8);
    char pad78[8];
    int (*make)(Key16 *, int);
} Api;
typedef struct Svc {
    char pad0[0x18];
    int (*start)(Init *);
    char pad1C[0x38 - 0x1C];
    int (*open)(int *, KeyW, u32);
    char pad3C[0x64 - 0x3C];
    void (*init)(Init *);
} Svc;

extern Svc *D_0064B4A8;
extern Api *D_0064B4B0;
extern int D_0064B4EC;
extern Entry D_00868848[256];
extern int func_00536078();
extern int func_00536308(void);
extern int func_00535780(int);
extern void *func_005A48D8(void *, int, u32);
extern void func_0053A878(void *);

int func_00534E18(int addr, int arg)
{
    Key16 key;
    Init init;
    int opened;
    Entry *e, *slot;
    u32 next;
    u32 i;
    int r;

    if (D_0064B4A8 == 0) return 0x10;
    D_0064B4B0->make(&key, addr);
    if (D_0064B4B0->isNull(key.id)) return func_00536308();
    if (arg == 0) return 0x17;
    if (D_0064B4EC == 0) {
        D_0064B4A8->init(&init);
        init.fn = func_00536078;
        r = func_00535780(D_0064B4A8->start(&init));
        if (r) return r;
        func_005A48D8(D_00868848, 0, 0x2000);
        D_0064B4EC = 1;
    }
    next = 0;
    slot = 0;
    e = D_00868848;
    for (i = 0; i < 256; i++, e++) {
        if (!e->used) slot = e;
        if (D_0064B4B0->same(key.id, e->key)) {
            u32 c = e->count;
            if (c >= next) next = (u16)(c + 1);
        }
    }
    if (slot == 0) return 8;
    slot->count = next;
    slot->used = 1;
    slot->arg = arg;
    *(KeyW *)&slot->key = *(KeyW *)&key.id;
    r = func_00535780(D_0064B4A8->open(&opened, *(KeyW *)&slot->key, slot->count));
    if (r) return r;
    if (opened) {
        slot->used = 2;
        func_0053A878(slot->f10);
    }
    return 0;
}
