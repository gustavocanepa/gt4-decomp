/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 5 of 275 instructions differ. Not part of the build. */
/* D367 sync: upstream PR #182 form (3 of 275) with the kind != 0x200 count row read as
 * &fs->tbl->rows[(id & 0xFF) + 1], the same access as the index reads, instead of an
 * address-cast row macro next to rows[] access to the same row (mixed access); 5 of 275 at
 * true length. */
/* Inserts the record key into the three sorted index lists of table id (by name, by key name, by
 * order). Each list is a run of 6-byte entries walked until a free (zero) entry or the first entry
 * that sorts after key; there the list is shifted open (func_004BD378) and key's id is written in.
 * Returns -1 when a listed record cannot be read, else 0. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Row Row;
struct Row {
    u8 *index;
    char pad4[6];
    u16 count;
    u16 extra;
    char padE[2];
};
typedef struct Table Table;
struct Table {
    char pad0[0x40];
    Row rows[16];
};
typedef struct Fs Fs;
struct Fs {
    char pad0[0x24];
    Table *tbl;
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
int func_004BC978(Table *, int, Rec *, int);
int func_004BD378(Table *, int, int, int, int);
int func_004BD8F0(const u8 *, const u8 *, unsigned, unsigned);
int func_004BDAE8(Table *, int, Rec *, int, const u8 **, int *);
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
    u8 *p;
    u16 cur;
    int cmp;
    int klen;
    u32 total;
    int r;
    Row *row;

    if (kind == 0x200) {
        total = (u16)(fs->tbl->rows[id & 0xFF].count + 1);
    } else {
        row = &fs->tbl->rows[(id & 0xFF) + 1];
        total = (u16)(row->count + row->extra + 1);
    }

    func_004BDAE8(fs->tbl, id, key, 4, &name0, &len0);
    if (kind == 0x200) {
        p = fs->tbl->rows[id & 0xFF].index + 10;
    } else {
        p = fs->tbl->rows[(id & 0xFF) + 1].index + 10;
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
        p = fs->tbl->rows[id & 0xFF].index + 6;
    } else {
        p = fs->tbl->rows[(id & 0xFF) + 1].index + 6;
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
        p = fs->tbl->rows[id & 0xFF].index + 8;
    } else {
        p = fs->tbl->rows[(id & 0xFF) + 1].index + 8;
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
