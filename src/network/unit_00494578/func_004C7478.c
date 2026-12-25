/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Info {
    char pad[4];
    u8 b4;
    u8 b5;
} Info;

typedef struct Entry {
    unsigned flags;
    union {
        Info *info;
        struct {
            signed char b4;
            u8 kind;
            short h6;
        } s;
    } u;
    short h8;
    short hA;
    short hC;
    short hE;
} Entry;

typedef struct List {
    u8 len;
    Entry *entries;
    u16 count;
    struct List *next;
} List;

#define POS(e) (((e)->flags & 0x100000) ? 1 : ((((e)->u.info->b4 & 0x3F) << 3) | ((e)->u.info->b5 >> 5)))
#define RANK(e) (((e)->flags & 0x100000) ? (e)->u.s.h6 : (((e)->flags & 0xC00000) ? 0 : ((e)->u.info->b5 & 0x1F)))
#define SPECIAL(p) (((p) >= 82 && (p) <= 88) || ((p) >= 434 && (p) <= 441))

int func_004C0D30(int, u16 *, unsigned *, List **);
int func_004C2758(int, int, int, Entry *);
void *func_004C4070(void *, const void *, unsigned);
int func_004C5958(const u16 *, int, u8 *);
int func_004C7140(int, void *, void *, void *, u8 *, u8, short, short, u8 *, int);
void func_004C8BB0(int, List *);
int func_004C8ED0(u16 *);
int func_004C9580(unsigned *, int);
int func_004C9658(short, unsigned *);

int func_004C7478(int owner, void *head, u16 *text, unsigned *allowed, List *prev, u8 *priority, int cmp, Entry *last)
{
    u8 xy[2];
    u16 buf[48];
    unsigned bits[12];
    u8 out[32];
    Entry e1s;
    Entry e2s;
    List *res;
    u16 kind = 0;
    u8 rest;
    u8 len2 = 0;
    u8 total;
    int n2;
    int n1;
    short best;
    int r;
    List *l;
    u16 tag;
    Entry *e1 = &e1s;
    Entry *e2 = &e2s;

    total = func_004C8ED0(text);
    rest = total - prev->len;
    if (rest == 0) return 0;
    n1 = -1;
    func_004C4070(buf, text + prev->len, rest * 2);
    buf[rest] = 0;
    n2 = -1;
    best = -1;
    res = 0;
    r = func_004C0D30(owner, buf, allowed, &res);
    if (r < 0) {
        func_004C8BB0(owner, res);
        return r;
    }
    for (l = res; l != 0; l = l->next) {
        int n = l->count;
        Entry *e = l->entries;
        while (n-- != 0) {
            u16 pos;
            int m;
            Entry *p;
            if (e->flags & 0xC00000) { e++; continue; }
            pos = POS(e);
            kind = pos;
            m = prev->count;
            p = prev->entries;
            while (m-- != 0) {
                u16 pos2;
                if (p->flags & 0xC00000) { p++; continue; }
                pos2 = POS(p);
                func_004C9658(pos2, bits);
                if (!func_004C9580(bits, pos)) { p++; continue; }
                if (SPECIAL(pos2)) {
                    n1 = func_004C5958(text, total, out);
                    if (n1 > 0) {
                        len2 = l->len;
                        func_004C4070(e2, e, 16);
                        break;
                    }
                }
                if (SPECIAL(pos) && n2 < 0) {
                    n2 = func_004C5958(buf, rest, out);
                }
                if (best < RANK(p)) {
                    best = RANK(p);
                    len2 = l->len;
                    func_004C4070(e1, p, 16);
                    func_004C4070(e2, e, 16);
                }
                p++;
            }
            if (prev->len < n1) {
                kind = 0xFFFF;
                break;
            }
            e++;
        }
    }
    if (n1 > 0) {
        func_004C2758(13, n1, 0, e1);
        tag = n1 + cmp;
        if (kind >= 89 && kind <= 91) {
            tag += len2;
            xy[1] = len2;
            xy[0] = n1;
            best = tag * 40;
            func_004C7140(owner, head, e1, e2, xy, tag, best, best, priority, cmp);
        } else {
            best = tag * 40;
            if (cmp != 0) best += 5;
            func_004C7140(owner, head, e1, 0, 0, tag, best, best, priority, cmp);
        }
    } else if (n2 > 0) {
        short score;
        xy[0] = prev->len;
        xy[1] = n2;
        tag = xy[0] + xy[1] + cmp;
        func_004C2758(13, n2, 0, e2);
        best += tag * 40;
        score = best + ((e1->flags & 0x100000) ? 0 : ((e1->flags & 0xC00000) ? e1->hC : e1->h8));
        func_004C7140(owner, head, e1, e2, xy, tag, best, score, priority, cmp);
    } else if (best >= 0) {
        xy[0] = prev->len;
        xy[1] = len2;
        tag = xy[0] + xy[1] + cmp;
        best += tag * 40;
        if (last->flags == e1->flags) best += 5;
        func_004C7140(owner, head, e1, e2, xy, tag, best, best, priority, cmp);
    }
    if (res != 0) func_004C8BB0(owner, res);
    return 0;
}
