/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Rec { u16 h0, h2; u8 bytes[6]; u16 hA, hC; u8 len1, len2; u32 tail; u16 h14; u16 pad16; u8 *p18, *p1c; };
struct Ent { u32 p; u32 size; u16 flag, a, b; char padE[2]; };
struct TblA { char pad0[0x40]; Ent e[16]; };
struct TblB { char pad0[0x50]; Ent e[16]; };
struct Rec6 { u8 b[6]; };
struct Obj { char pad[0x24]; char *tbl; };
struct Out { u16 h0; char pad2[0x12]; u16 h14; };
extern "C" int func_004BC758(char *, u16, Rec *);
extern "C" int func_004BC978(char *, u16, Rec *, int);
extern "C" int func_004BD038(Obj *, u16, int, int, u32);
#define ENT(tbl, id, off) ((Ent *)((u32)(tbl) + (((id) & 0xFF) * 16 + (off))))
static inline int get16(const u8 *p) { return (p[0] << 8) | p[1]; }
extern "C" int func_004BD4A8(Obj *self, u16 id, u32 arg, Out *out, int mode) {
    Rec rec;
    char *tbl = self->tbl;
    int count = 0;
    int first = 0;
    int last = 0;
    int j;
    u16 prev;
    u8 *p;
    u32 off;
    int i;
    int r;
    switch (mode) {
    case 1: {
        Ent *e = ENT(tbl, id, 0x50);
        first = 1;
        last = e->a;
        if ((id & 0xFF00) == 0x200) count = ((TblA *)tbl)->e[id & 0xFF].flag;
        else count = e->flag;
        break;
    }
    case 2:
    case 3: {
        Ent *e = ENT(tbl, id, 0x50);
        first = e->a + 1;
        last = e->a + e->b;
        if ((id & 0xFF00) == 0x200) count = ((TblA *)tbl)->e[id & 0xFF].flag;
        else count = e->flag;
        break;
    }
    }
    off = first * 20;
    if ((id & 0xFF00) == 0x200) {
        Ent *e = ENT(tbl, id, 0x40);
        p = (u8 *)&((Rec6 *)(e->p + off))[e->a] + 6;
    } else {
        Ent *e = ENT(tbl, id, 0x50);
        p = (u8 *)&((Rec6 *)(e->p + off))[e->a + e->b] + 6;
    }
    for (j = first; j <= last; j++) {
        if ((p[0] | p[1]) == 0) break;
        p += 20;
    }
    if (j > last) return 0x80003A6C;
    p = (u8 *)(((id & 0xFF00) == 0x200 ? ((TblA *)tbl)->e[id & 0xFF].p : ((TblB *)tbl)->e[id & 0xFF].p) + 8);
    prev = 0;
    if (count < 2) {
        r = func_004BD038(self, id, 0, 0, arg);
        if (r < 0) return r;
        if (r == 0) return 0x80003A6C;
    } else {
        for (i = 0; i < count; i++) {
            int next;
            if (i == 0) {
                prev = 0;
                next = get16(p);
            } else {
                next = 0;
                prev = get16(p);
                p += 6;
                if (i != count - 1) next = get16(p);
            }
            r = func_004BD038(self, id, prev, next, arg);
            if (r > 0) break;
            if (r < 0) return r;
        }
        if (i >= count) return 0x80003A6C;
    }
    rec.h0 = prev;
    if (func_004BC978(tbl, id, &rec, 0) < 0) return 0x80001E6C;
    out->h0 = j;
    out->h14 = func_004BC758(tbl, id, &rec);
    return 0;
}
