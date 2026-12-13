/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 10 of 275 instructions differ. Not part of the build. */
/* Inserts a record into three sorted index lists of a table (by name, by key name, by order).
 * A single exit (r, goto out) instead of the early returns turns two of the loop-head beql into
 * retail's plain beqz. Left: the first func_004BC978 test is still blezl (retail blez), and the
 * 0xFFFF mask of the count is scheduled into the first func_004BDAE8 call's delay slot here,
 * while retail issues it before the argument copies. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Ent Ent;
struct Ent {
    u32 p;
    char pad4[6];
    u16 a;
    u16 b;
    char padE[2];
};
typedef struct TblA TblA;
struct TblA {
    char pad0[0x40];
    Ent e[16];
};
typedef struct TblB TblB;
struct TblB {
    char pad0[0x50];
    Ent e[16];
};
typedef struct Fs Fs;
struct Fs {
    char pad0[0x24];
    char *tbl;
};
typedef struct Rec Rec;
struct Rec {
    u16 id;
    char pad2[0xD];
    u8 len;
    char pad10[4];
    u16 order;
    char pad16[6];
    u8 *name;
};

int func_004BC818(u16 *, u8 *, int);
void func_004BC868(u8 *, const u16 *, int);
int func_004BC978(void *, int, Rec *, int);
int func_004BD378(char *, int, int, int, int);
int func_004BD8F0(const u8 *, const u8 *, unsigned, unsigned);
int func_004BDAE8(void *, int, Rec *, int, const u8 **, int *);
int func_004C92D8(const u8 *, const u8 *, u32);

int func_004BDF68(Fs *fs, u16 id, Rec *key)
{
    int kind = id & 0xFF00;
    Rec rec;
    u16 idx;
    const u8 *name0;
    int len0 = 0;
    const u8 *name1;
    int len1 = 0;
    int cnt;
    u8 *base;
    u8 *p;
    u16 cur;
    int cmp;
    int klen;
    Ent *e;
    u32 total;
    int r;

    if (kind == 0x200) {
        cnt = ((TblA *)fs->tbl)->e[id & 0xFF].a;
    } else {
        e = (Ent *)((u32)fs->tbl + ((id & 0xFF) * 16 + 0x50));
        cnt = e->a + e->b;
    }
    cnt += 1;
    total = cnt & 0xFFFF;

    func_004BDAE8(fs->tbl, id, key, 4, &name0, &len0);
    if (kind == 0x200) {
        p = (u8 *)((TblA *)fs->tbl)->e[id & 0xFF].p + 10;
    } else {
        p = (u8 *)((TblB *)fs->tbl)->e[id & 0xFF].p + 10;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->id, 1);
            break;
        }
        rec.id = idx;
        if (func_004BC978(fs->tbl, id, &rec, 0) <= 0) { r = -1; goto out; }
        func_004BDAE8(fs->tbl, id, &rec, 4, &name1, &len1);
        cmp = func_004BD8F0(name0, name1, len0, len1);
        if (cmp == 0 && len0 == len1) {
            len1 = rec.len;
            klen = key->len;
            cmp = func_004C92D8(key->name, rec.name, klen < len1 ? klen : len1);
        } else {
            klen = len0;
        }
        if (cmp < 0 || (cmp == 0 && len1 >= klen)) {
            func_004BD378(fs->tbl, id, 4, cur, 1);
            func_004BC868(p, &key->id, 1);
            break;
        }
    }

    func_004BDAE8(fs->tbl, id, key, 0, &name0, &len0);
    if (kind == 0x200) {
        p = (u8 *)((TblA *)fs->tbl)->e[id & 0xFF].p + 6;
    } else {
        p = (u8 *)((TblB *)fs->tbl)->e[id & 0xFF].p + 6;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->id, 1);
            break;
        }
        rec.id = idx;
        if (func_004BC978(fs->tbl, id, &rec, 0) < 0) { r = -1; goto out; }
        func_004BDAE8(fs->tbl, id, &rec, 0, &name1, &len1);
        klen = len1;
        cmp = func_004C92D8(name0, name1, len0 < klen ? len0 : klen);
        if (cmp < 0 || (cmp == 0 && len0 < len1)) {
            func_004BD378(fs->tbl, id, 0, cur, 1);
            func_004BC868(p, &key->id, 1);
            break;
        }
    }

    if (kind == 0x200) {
        p = (u8 *)((TblA *)fs->tbl)->e[id & 0xFF].p + 8;
    } else {
        p = (u8 *)((TblB *)fs->tbl)->e[id & 0xFF].p + 8;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->id, 1);
            break;
        }
        rec.id = idx;
        if (func_004BC978(fs->tbl, id, &rec, 0) < 0) { r = -1; goto out; }
        if (key->order < rec.order) {
            func_004BD378(fs->tbl, id, 2, cur, 1);
            func_004BC868(p, &key->id, 1);
            break;
        }
    }
    r = 0;
out:
    return r;
}
