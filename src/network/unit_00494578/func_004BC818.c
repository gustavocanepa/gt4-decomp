/* compiler: ee-gcc2.96-no-strict-aliasing */
/* The conversion engine's dictionary records (include/conversion_dictionary.h): packing, checksums, the three sorted
 * index columns, searching them and inserting a record (func_004BDF68).
 *
 * These 20 functions are kept as one C file. The original compiler treats two callees of func_004BDF68, func_004BC818 and
 * func_004BDAE8, as functions that cannot throw, which in C it knows only from a body earlier in the same file (see
 * tools/unit_map.py). That these functions share a file follows from that; where the original file began and ended is
 * inferred. */
#include "conversion_dictionary.h"

typedef struct IndexRow {
    u8 b[6];
} IndexRow;

/* Entry of dictionary id in the array at offset off (0x40 for kind 0x200, else 0x50). The original adds the entry's
 * offset to off before it adds the dictionary's address, which &dictionary->kind300[id & 0xFF] does not give. */
#define ENT(tbl, id, off) ((DictionaryEntry *)((u32)(tbl) + (((id) & 0xFF) * 16 + (off))))

u8 *func_004C0508(ConversionDictionary *, u16, u16);
u16 func_004BC758(ConversionDictionary *, u16, DictionaryRecord *);
u16 func_004C07F8(void *, int, int, int);
int func_004C4CB8(u16);
s32 func_004C8ED0(u16 *);
void func_004C8F68(u16 *, u16 *, s32);
void func_004C8FD8(void *, s32);
int func_004C92D8(const u8 *, const u8 *, u32);
void *func_004C3E98(u8 *, int, u32);
int func_004BD8F0(const u8 *, const u8 *, unsigned, unsigned);
int func_004BDD68(ConversionContext *, u16, const u8 *, int, int, u16 *, int *);

/* Reads bytes / 2 big-endian 16-bit values from src. */
void func_004BC818(u16 *dst, u8 *src, s32 bytes) {
    s32 count = bytes / 2;
    while (count > 0) {
        s32 v = *src << 8;
        src++;
        *dst = v;
        v = v | *src;
        src++;
        *dst = v;
        dst++;
        count--;
    }
}

/* Writes count 16-bit values to dst, big-endian. */
void func_004BC868(u8 *dst, const u16 *src, int count) {
    while (count > 0) {
        u16 v = *src++;
        *dst++ = v >> 8;
        *dst++ = v;
        count--;
    }
}

u16 func_004BC8A0(DictionaryRecord *h) {
    int i;
    u16 sum;
    sum = 1;
    sum += h->bytes[0];
    sum += h->bytes[1];
    sum += h->bytes[2];
    sum += h->bytes[3];
    sum += h->bytes[4];
    sum += h->bytes[5];
    sum += (h->hA >> 8) + (h->hA & 0xFF);
    sum += (h->u.s.hC >> 8) + (h->u.s.hC & 0xFF);
    sum += h->u.s.len1;
    sum += h->u.s.len2;
    for (i = 0; i < h->u.s.len1; i++) sum += h->p18[i];
    for (i = 0; i < h->u.s.len2; i++) sum += h->p1c[i];
    return sum;
}

/* First address past a dictionary's data. */
#define END(tbl, id) (((id) & 0xFF00) == 0x200 \
    ? tbl->kind200[(id) & 0xFF].data + tbl->kind200[(id) & 0xFF].size \
    : tbl->kind300[(id) & 0xFF].data + tbl->kind300[(id) & 0xFF].size)
static inline u8 *destination(u8 *base, u32 off, u32 count)
{
    base += off;
    base += count * 6;
    base += 6;
    return base;
}

/* Reads record rec->index of a dictionary into *rec (inverse of func_004BCC50). Returns 0 for an empty
   record, -1 for a bad index, payload span or (when check is set) checksum, 1 otherwise. */
int func_004BC978(ConversionDictionary *tbl, u16 id, DictionaryRecord *rec, int check) {
    int index = rec->index;
    int limit;
    u32 off;
    u8 *src;
    u8 *p;
    int n1, n2;
    u16 *h14;
    if ((id & 0xFF00) == 0x200) limit = tbl->kind200[id & 0xFF].a;
    else { DictionaryEntry *e = ENT(tbl, id, 0x50); limit = e->a + e->b; }
    if (index >= limit + 1) return -1;
    off = index * 20;
    if ((id & 0xFF00) == 0x200) {
        DictionaryEntry *e = ENT(tbl, id, 0x40);
        src = destination(e->data, off, e->a);
    } else {
        DictionaryEntry *e = ENT(tbl, id, 0x50);
        src = destination(e->data, off, e->a + e->b);
    }
    func_004BC818(&rec->checksum, src, 2);
    if (rec->checksum == 0) return 0;
    h14 = &rec->h14;
    rec->bytes[0] = src[2]; rec->bytes[1] = src[3]; rec->bytes[2] = src[4];
    rec->bytes[3] = src[5]; rec->bytes[4] = src[6]; rec->bytes[5] = src[7];
    func_004BC818(&rec->hA, src + 8, 2);
    func_004BC818(&rec->u.s.hC, src + 10, 2);
    rec->u.s.len1 = src[12]; rec->u.s.len2 = src[13];
    rec->tail.word = ((u32)src[14] << 24) | (src[15] << 16) | (src[16] << 8) | src[17];
    func_004BC818(h14, src + 18, 2);
    p = func_004C0508(tbl, id, *h14);
    rec->p18 = p;
    if (p == 0 || p >= END(tbl, id) - 1) return -1;
    n1 = rec->u.s.len1; n2 = rec->u.s.len2; p = rec->p18;
    if (END(tbl, id) - n1 - n2 - 1 < p) return -1;
    rec->p1c = p + n1;
    if (check && func_004BC8A0(rec) != rec->checksum) return -1;
    return 1;
}

void func_004BCC50(ConversionContext *fs,DictionaryRecord *rec,u16 id) {
    ConversionDictionary *tbl=fs->dictionary;
    u32 off=rec->index*20;
    u8 *out;
    u16 *h;
    u16 *h14;
    u8 *cursor;
    u8 *d;
    int i;
    if ((id&0xff00)==0x200) {
        DictionaryEntry *e=ENT(tbl, id, 0x40);
        out=destination(e->data,off,e->a);
    } else {
        DictionaryEntry *e=ENT(tbl, id, 0x50);
        out=destination(e->data,off,e->a+e->b);
    }
    rec->checksum=0;
    h=&rec->checksum;
    h14=&rec->h14;
    func_004BC868(out,h,1);
    out[2]=rec->bytes[0]; out[3]=rec->bytes[1]; out[4]=rec->bytes[2];
    out[5]=rec->bytes[3]; out[6]=rec->bytes[4]; out[7]=rec->bytes[5];
    func_004BC868(out+8,&rec->hA,1);
    func_004BC868(out+10,&rec->u.s.hC,1);
    out[12]=rec->u.s.len1; out[13]=rec->u.s.len2;
    out[14]=rec->tail.b[3]; out[15]=rec->tail.b[2]; out[16]=rec->tail.b[1]; out[17]=rec->tail.b[0];
    func_004BC868(out+18,h14,1);
    *h=func_004BC8A0(rec);
    if (rec->p18) {
        d=func_004C0508(tbl,id,*h14);
        cursor=rec->p18;
        if (d) for(i=0;i<rec->u.s.len1;i++) *d++ = *cursor++;
    }
    if (rec->p1c) {
        cursor=rec->p1c;
        d=func_004C0508(tbl,id,rec->h14);
        if(d) {
            d+=rec->u.s.len1;
            for(i=0;i<rec->u.s.len2;i++) *d++ = *cursor++;
        }
    }
    func_004BC868(out,h,1);
}

s32 func_004BCE90(ConversionContext *obj, DictionaryRecord *q, u16 key, u16 *out)
{
    DictionaryRecord e;
    DictionaryRecord *ep = &e;
    u16 v;
    s32 cnt;
    s32 r;
    s32 i;
    const u8 *a2;
    s32 a3;

    v = 0;
    cnt = 0;
    *out = 0;
    if ((key & 0xFF00) == 0x200) {
        a3 = q->u.s.len1;
        a2 = q->p18;
    } else {
        a3 = q->bytes[4];
        a2 = q->p18 + q->u.s.len1 - a3;
    }
    r = func_004BDD68(obj, key, a2, a3, 4, &v, &cnt);
    if (r <= 0) {
        return 0;
    }
    for (i = 0; i < cnt; i++) {
        ep->index = func_004C07F8(obj->dictionary, key, v, 4);
        r = func_004BC978(obj->dictionary, key, ep, 0);
        if (r > 0 && (q->u.w0C & 0xFFFF0000) == (ep->u.w0C & 0xFFFF0000) &&
            func_004BD8F0(q->p18, ep->p18, q->u.s.len1, ep->u.s.len1) == 0 && q->hA == ep->hA && q->u.s.hC == ep->u.s.hC) {
            r = func_004C92D8((const u8 *)q->p1c, (const u8 *)ep->p1c, ep->u.s.len2);
            if (r == 0) {
                *out = ep->index;
                return r;
            }
        }
        v = v + 1;
    }
    return 0;
}

u32 func_004BD038(ConversionContext *obj, unsigned short id, int a2, int a3, u32 s4) {
    DictionaryRecord sp;
    DictionaryRecord sp20;
    DictionaryRecord *p = &sp;
    DictionaryRecord *q = &sp20;
    u8 *sp40;
    u8 *s1;
    u8 *a0;
    u8 *s3;
    u16 r;
    sp40 = func_004C0508(obj->dictionary, id, 0);
    if ((id & 0xFF00) == 0x200) {
        s3 = obj->dictionary->kind200[id & 0xFF].data + obj->dictionary->kind200[id & 0xFF].size - 1;
    } else {
        s3 = obj->dictionary->kind300[id & 0xFF].data + obj->dictionary->kind300[id & 0xFF].size - 1;
    }
    s1 = sp40;
    if (a2 != 0) {
        p->index = a2;
        if (func_004BC978(obj->dictionary, id, p, 0) <= 0) return 0x80001E70;
        r = func_004BC758(obj->dictionary, id, p);
        if (r == 0) return r;
        s1 = func_004C0508(obj->dictionary, id, r);
        if (s1 == 0) return 0;
    }
    a0 = s3;
    if (a3 != 0) {
        q->index = a3;
        if (func_004BC978(obj->dictionary, id, q, 0) < 0) return 0x80001E70;
        a0 = func_004C0508(obj->dictionary, id, q->h14);
        if (a0 == 0) return 0;
    }
    if (a0 < sp40 + s4 || s3 - s4 < s1 || a0 < s1 + s4) return 0;
    return 1;
}

void func_004BD1F0(DictionaryRecord *arg0) {
    arg0->index = 0;
    arg0->bytes[0] = 0;
    arg0->bytes[1] = 0;
    arg0->bytes[2] = 0;
    arg0->bytes[3] = 0;
    arg0->bytes[4] = 0;
    arg0->bytes[5] = 0;
    arg0->hA = 0;
    arg0->u.s.hC = 0;
    arg0->u.s.len1 = 0;
    arg0->u.s.len2 = 0;
    arg0->h14 = 0;
    arg0->p18 = 0;
    arg0->p1c = 0;
    arg0->tail.word = 0;
}

void func_004BD230(ConversionContext *fs, u16 id) {
    DictionaryRecord q;
    int kind = id & 0xff00;
    ConversionDictionary *tbl = fs->dictionary;
    u8 *ptr;
    u32 size;
    if (kind == 0x200) tbl->kind200[(id & 0xff)].used = 1;
    else tbl->kind300[(id & 0xff)].used = 1;
    if (kind == 0x200) ptr = tbl->kind200[(id & 0xff)].data;
    else ptr = tbl->kind300[(id & 0xff)].data;
    if (kind == 0x200) size = tbl->kind200[id & 0xFF].a * 26 + 26;
    else {
        DictionaryEntry *e = ENT(tbl, id, 0x50);
        size = (e->a + e->b) * 26 + 26;
    }
    func_004C3E98(ptr, 0, size);
    func_004BD1F0(&q);
    func_004BCC50(fs, &q, id);
    func_004BDA70(fs, id, 0, 0x100);
    func_004BDA70(fs, id, 4, 0x100);
    func_004BDA70(fs, id, 2, 0x100);
}

/* Opens (insert > 0) or closes a gap at index idx in one index column (byte offset off): shifts the
 * column's values up from the end, or down over idx and clears the last one. */
int func_004BD378(ConversionDictionary *tbl, unsigned short id, int off, int idx, int insert) {
    int count;
    int i;
    unsigned char *cur;
    unsigned char *next;
    if ((id & 0xFF00) == 0x200) count = tbl->kind200[id & 0xFF].used;
    else count = tbl->kind300[id & 0xFF].used;
    if (insert > 0) {
        int o = count * 6;
        if ((id & 0xFF00) == 0x200) next = tbl->kind200[id & 0xFF].data + o + off;
        else next = tbl->kind300[id & 0xFF].data + o + off;
        for (i = count; i >= idx; i--) {
            cur = next - 6;
            next[0] = cur[0];
            next[1] = cur[1];
            next = cur;
        }
    } else {
        int o = idx * 6;
        if ((id & 0xFF00) == 0x200) cur = tbl->kind200[id & 0xFF].data + o + off;
        else cur = tbl->kind300[id & 0xFF].data + o + off;
        for (i = idx; i < count - 1; i++) {
            next = cur + 6;
            cur[0] = next[0];
            cur[1] = next[1];
            cur = next;
        }
        cur[0] = 0;
        cur[1] = 0;
    }
    return 0;
}

static inline int get16(const u8 *p) { return (p[0] << 8) | p[1]; }

int func_004BD4A8(ConversionContext *self, u16 id, u32 arg, DictionaryRecord *out, int mode) {
    DictionaryRecord rec;
    ConversionDictionary *tbl = self->dictionary;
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
        DictionaryEntry *e = ENT(tbl, id, 0x50);
        first = 1;
        last = e->a;
        if ((id & 0xFF00) == 0x200) count = tbl->kind200[id & 0xFF].used;
        else count = e->used;
        break;
    }
    case 2:
    case 3: {
        DictionaryEntry *e = ENT(tbl, id, 0x50);
        first = e->a + 1;
        last = e->a + e->b;
        if ((id & 0xFF00) == 0x200) count = tbl->kind200[id & 0xFF].used;
        else count = e->used;
        break;
    }
    }
    off = first * 20;
    if ((id & 0xFF00) == 0x200) {
        DictionaryEntry *e = ENT(tbl, id, 0x40);
        p = (u8 *)&((IndexRow *)(e->data + off))[e->a] + 6;
    } else {
        DictionaryEntry *e = ENT(tbl, id, 0x50);
        p = (u8 *)&((IndexRow *)(e->data + off))[e->a + e->b] + 6;
    }
    for (j = first; j <= last; j++) {
        if ((p[0] | p[1]) == 0) break;
        p += 20;
    }
    if (j > last) return 0x80003A6C;
    p = ((id & 0xFF00) == 0x200 ? tbl->kind200[id & 0xFF].data : tbl->kind300[id & 0xFF].data) + 8;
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
    rec.index = prev;
    if (func_004BC978(tbl, id, &rec, 0) < 0) return 0x80001E6C;
    out->index = j;
    out->h14 = func_004BC758(tbl, id, &rec);
    return 0;
}

s32 func_004BD7B0(s32 arg0, char *out, u16 *in, s32 mode) {
    u16 buf[64];
    s32 i;
    s32 bad = 0;
    s32 len = func_004C8ED0(in);
    char *p;
    if (len >= 0x40) len = 0x3F;
    if (mode == 1) {
        func_004C8F68(buf, in, len);
        in = buf;
    }
    i = 0;
    if (len > 0) {
        s32 invalid = -1;
        p = out;
        for (i = 0; i < len; i++) {
            s32 c = func_004C4CB8(in[i]);
            if (c < 0) {
                *p = invalid;
                bad = 1;
            } else {
                *p = c;
            }
            p++;
        }
    }
    out[i] = 0;
    return bad;
}

s32 func_004BD890(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[0x80];
    func_004C8FD8(buf, arg2);
    func_004BD7B0(arg0, (char *)arg1, (u16 *)buf, arg3);
    return 0;
}

int func_004BD8F0(const u8 *p, const u8 *q, unsigned lp, unsigned lq) {
    const u8 *pe;
    const u8 *qe;
    if (lp == 0 || lq == 0) {
        if (lp == lq) return 0;
        return lp < lq ? -1 : 1;
    }
    pe = p + lp - 1;
    qe = q + lq - 1;
    while (p < pe && q < qe) {
        if (*pe != *qe) return *pe - *qe;
        --pe;
        --qe;
    }
    if (*pe != *qe) return *pe - *qe;
    if (lp == lq) return 0;
    return lp > lq ? 1 : -1;
}

int func_004BD9A8(const u8 *p, const u8 *q, unsigned lp, unsigned lq, unsigned n) {
    const u8 *pe;
    const u8 *qe;
    if (n == 0) return 0;
    if (lp == 0 || lq == 0) {
        if (lp == lq) return 0;
        return lp < lq ? -1 : 1;
    }
    pe = p + lp - 1;
    qe = q + lq - 1;
    if (p < pe && q < qe) {
        do {
            if (*pe != *qe) return *pe - *qe;
            pe--;
            qe--;
            n--;
        } while (p < pe && q < qe && n != 0);
    }
    if (n != 0) {
        if (*pe != *qe) return *pe - *qe;
    }
    return 0;
}

int func_004BDA70(ConversionContext *o, unsigned short code, int off, int flag) {
    unsigned short value;
    unsigned char *p;
    if (flag == 0) value = 0;
    else value = 0x100;
    if ((code & 0xff00) == 0x200) p = o->dictionary->kind200[code & 0xff].data + off;
    else p = o->dictionary->kind300[code & 0xff].data + off;
    func_004BC868(p, &value, 1);
    return 0;
}

int func_004BDAE8(ConversionDictionary *tbl, int flags, DictionaryRecord *b, int mode, const u8 **out0, int *out1) {
    if ((flags & 0xff00) == 0x200) {
        *out0 = b->p18;
        *out1 = b->u.s.len1;
    } else {
        if (!mode)
            *out1 = b->bytes[4] + b->bytes[1];
        else
            *out1 = b->bytes[4];
        *out0 = b->p18 + b->u.s.len1 - *out1;
    }
    return 0;
}

int func_004BDB48(ConversionContext *self, u16 id, const u8 *key, int keyLength, int mode, int start, u16 *first, int *exact) {
    DictionaryRecord d;
    const u8 *name;
    int length;
    int count;
    int found;
    int total;
    int i;
    u8 *p;
    int off;
    int kind = id & 0xFF00;
    DictionaryRecord *pd = &d;
    *first = 0;
    name = 0;
    length = 0;
    *exact = 0;
    count = 0;
    found = 0;
    if (kind == 0x200) {
        ConversionDictionary *tbl = self->dictionary;
        total = tbl->kind200[id & 0xFF].used;
    } else {
        ConversionDictionary *tbl = self->dictionary;
        total = tbl->kind300[id & 0xFF].used;
    }
    off = start * 6;
    if (kind == 0x200) {
        p = self->dictionary->kind200[id & 0xFF].data + off + mode;
    } else {
        p = self->dictionary->kind300[id & 0xFF].data + off + mode;
    }
    for (i = start; i < total; i++) {
        int r;
        func_004BC818(&d.index, p, 2);
        p += 6;
        if (func_004BC978(self->dictionary, id, pd, 0) <= 0) return 0x80001E7C;
        func_004BDAE8(self->dictionary, id, pd, mode, &name, &length);
        if (length >= keyLength) {
            if (mode == 0) {
                r = func_004C92D8(key, name, keyLength);
            } else {
                r = func_004BD9A8(key, name, keyLength, length, keyLength);
            }
            if (r == 0) {
                count++;
                if (!found) {
                    *first = i;
                    found = 1;
                }
                if (keyLength == length) (*exact)++;
            } else if (r < 0) {
                break;
            }
        } else if (found) {
            break;
        }
    }
    return count;
}

static inline int midpoint(int a, int b) { return (a + b) / 2; }

int func_004BDD68(ConversionContext *obj, u16 key, const u8 *input, int length, int mode, u16 *out, int *out2) {
    DictionaryRecord token;
    DictionaryRecord *pt = &token;
    const u8 *data = 0;
    int size = 0;
    int found = 0;
    int low = 1;
    int high;
    int middle;
    *out = 0;
    *out2 = 0;
    if ((key & 0xff00) == 0x200) { ConversionDictionary *base = obj->dictionary; high = base->kind200[key & 0xFF].used - 1; }
    else { ConversionDictionary *base = obj->dictionary; high = base->kind300[key & 0xFF].used - 1; }
    middle = midpoint(high, low);
    if (high > 0) {
        do {
            int n;
            int cmp;
            pt->index = func_004C07F8(obj->dictionary, key, middle, mode);
            if (func_004BC978(obj->dictionary, key, pt, 0) <= 0) return -1;
            func_004BDAE8(obj->dictionary, key, pt, mode, &data, &size);
            n = length < size ? length : size;
            if (mode == 0) cmp = func_004C92D8(input, data, n);
            else cmp = func_004BD9A8(input, data, length, size, n);
            if (cmp == 0 && size >= length) {
                high = middle - 1;
                found = 1;
            } else if (cmp < 0) high = middle - 1;
            else low = middle + 1;
            middle = midpoint(high, low);
        } while (high >= low);
    }
    if (found == 0) return 0;
    return func_004BDB48(obj, key, input, length, mode, low, out, out2);
}

/* Inserts key into the three sorted index columns of dictionary id. Each column is walked until a free
 * (zero) row or the first record that sorts after key; there the column is shifted open
 * (func_004BD378) and key's index is written in. Returns -1 when a listed record cannot be read,
 * else 0. */
int func_004BDF68(ConversionContext *fs, u16 id, DictionaryRecord *key)
{
    int kind = id & 0xFF00;
    DictionaryRecord rec;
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
    DictionaryEntry *row;

    if (kind == 0x200) {
        total = (u16)(fs->dictionary->kind200[id & 0xFF].a + 1);
    } else {
        row = ENT(fs->dictionary, id, 0x50);
        total = (u16)(row->a + row->b + 1);
    }

    func_004BDAE8(fs->dictionary, id, key, 4, &name0, &len0);
    if (kind == 0x200) {
        p = fs->dictionary->kind200[id & 0xFF].data + 10;
    } else {
        p = fs->dictionary->kind300[id & 0xFF].data + 10;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->index, 1);
            break;
        }
        rec.index = idx;
        if (func_004BC978(fs->dictionary, id, &rec, 0) <= 0) return -1;
        func_004BDAE8(fs->dictionary, id, &rec, 4, &name1, &len1);
        cmp = func_004BD8F0(name0, name1, len0, len1);
        if (cmp == 0 && len0 == len1) {
            len1 = rec.u.s.len2;
            klen = key->u.s.len2;
            cmp = func_004C92D8(key->p1c, rec.p1c, klen < len1 ? klen : len1);
        } else {
            klen = len0;
        }
        if (cmp < 0 || (cmp == 0 && len1 >= klen)) {
            func_004BD378(fs->dictionary, id, 4, cur, 1);
            func_004BC868(p, &key->index, 1);
            break;
        }
    }

    func_004BDAE8(fs->dictionary, id, key, 0, &name0, &len0);
    if (kind == 0x200) {
        p = fs->dictionary->kind200[id & 0xFF].data + 6;
    } else {
        p = fs->dictionary->kind300[id & 0xFF].data + 6;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->index, 1);
            break;
        }
        rec.index = idx;
        if (func_004BC978(fs->dictionary, id, &rec, 0) < 0) return -1;
        func_004BDAE8(fs->dictionary, id, &rec, 0, &name1, &len1);
        klen = len1;
        cmp = func_004C92D8(name0, name1, len0 < klen ? len0 : klen);
        if (cmp < 0 || (cmp == 0 && len0 < len1)) {
            func_004BD378(fs->dictionary, id, 0, cur, 1);
            func_004BC868(p, &key->index, 1);
            break;
        }
    }

    if (kind == 0x200) {
        p = fs->dictionary->kind200[id & 0xFF].data + 8;
    } else {
        p = fs->dictionary->kind300[id & 0xFF].data + 8;
    }
    for (cur = 1; cur < total; cur++, p += 6) {
        func_004BC818(&idx, p, 2);
        if (idx == 0) {
            func_004BC868(p, &key->index, 1);
            break;
        }
        rec.index = idx;
        if (func_004BC978(fs->dictionary, id, &rec, 0) < 0) return -1;
        if (key->h14 < rec.h14) {
            func_004BD378(fs->dictionary, id, 2, cur, 1);
            func_004BC868(p, &key->index, 1);
            break;
        }
    }
    return 0;
}
