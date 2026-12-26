/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

typedef unsigned char u8;
typedef unsigned short u16;

/* Only used for entries that are not indexed. */
#define POS(e) (((e)->flags & ENTRY_GENERATED) ? 1 : wordPosition((e)->payload.word.word))
#define SPECIAL(p) (((p) >= 82 && (p) <= 88) || ((p) >= 434 && (p) <= 441))

void *func_004C4070(void *, const void *, unsigned);
int func_004C5958(const u16 *, int, u8 *);
int func_004C8ED0(u16 *);
int func_004C9580(unsigned *, int);
int func_004C9658(short, unsigned *);

int func_004C7478(struct ConversionContext *owner, struct Candidate **head, u16 *text, unsigned *allowed,
                  struct Run *prev, struct Prefix *prefix, int prefixLength, struct Entry *last)
{
    u8 xy[2];
    u16 buf[48];
    unsigned bits[10];
    u8 out[32];
    struct Entry e1s;
    struct Entry e2s;
    struct Run *res;
    u16 kind = 0;
    u8 rest;
    u8 len2 = 0;
    u8 total;
    int n2;
    int n1;
    short best;
    int r;
    struct Run *l;
    u16 tag;
    struct Entry *e1 = &e1s;
    struct Entry *e2 = &e2s;

    total = func_004C8ED0(text);
    rest = total - prev->length;
    if (rest == 0) return 0;
    n1 = -1;
    func_004C4070(buf, text + prev->length, rest * 2);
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
        struct Entry *e = (struct Entry *)l->data;
        while (n-- != 0) {
            u16 pos;
            int m;
            struct Entry *p;
            if (e->flags & ENTRY_INDEXED) { e++; continue; }
            pos = POS(e);
            kind = pos;
            m = prev->count;
            p = (struct Entry *)prev->data;
            while (m-- != 0) {
                u16 pos2;
                if (p->flags & ENTRY_INDEXED) { p++; continue; }
                pos2 = POS(p);
                func_004C9658(pos2, bits);
                if (!func_004C9580(bits, pos)) { p++; continue; }
                if (SPECIAL(pos2)) {
                    n1 = func_004C5958(text, total, out);
                    if (n1 > 0) {
                        len2 = l->length;
                        func_004C4070(e2, e, 16);
                        break;
                    }
                }
                if (SPECIAL(pos) && n2 < 0) {
                    n2 = func_004C5958(buf, rest, out);
                }
                if (best < ENTRY_RANK(p)) {
                    best = ENTRY_RANK(p);
                    len2 = l->length;
                    func_004C4070(e1, p, 16);
                    func_004C4070(e2, e, 16);
                }
                p++;
            }
            if (prev->length < n1) {
                kind = 0xFFFF;
                break;
            }
            e++;
        }
    }
    if (n1 > 0) {
        func_004C2758(13, n1, 0, e1);
        tag = n1 + prefixLength;
        if (kind >= 89 && kind <= 91) {
            tag += len2;
            xy[1] = len2;
            xy[0] = n1;
            best = tag * 40;
            func_004C7140(owner, head, e1, e2, xy, tag, best, best, prefix, prefixLength);
        } else {
            best = tag * 40;
            if (prefixLength != 0) best += 5;
            func_004C7140(owner, head, e1, 0, 0, tag, best, best, prefix, prefixLength);
        }
    } else if (n2 > 0) {
        short score;
        xy[0] = prev->length;
        xy[1] = n2;
        tag = xy[0] + xy[1] + prefixLength;
        func_004C2758(13, n2, 0, e2);
        best += tag * 40;
        score = best + ENTRY_ADJUSTMENT(e1);
        func_004C7140(owner, head, e1, e2, xy, tag, best, score, prefix, prefixLength);
    } else if (best >= 0) {
        xy[0] = prev->length;
        xy[1] = len2;
        tag = xy[0] + xy[1] + prefixLength;
        best += tag * 40;
        if (last->flags == e1->flags) best += 5;
        func_004C7140(owner, head, e1, e2, xy, tag, best, best, prefix, prefixLength);
    }
    if (res != 0) func_004C8BB0(owner, res);
    return 0;
}
