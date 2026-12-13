/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (if (0) { fail: } block; do-while(1) pool release loops; p and scratch locals reused for unrelated values). Rewritten naturally it is 396 of 582 instructions off. Not part of the build. */
/* Builds the entry list for a text: two lookups (func_004C8438, func_004C80E0) plus one per node from func_004C0D00,
 * joined into one list. When src is given it is prepended, and every entry's formatted string (func_004C8718) is
 * checked: entries already stored in the string pools (up to five 0x800-byte pools, length-prefixed u16 strings) are
 * dropped, new strings are appended to a pool with room, and when no pool has room the entry is compared against
 * the earlier unpooled ones and dropped if it repeats. Written in C. The scratch pointers p, a and b are shared by
 * the search, the room check and the copy, which gives the original's register allocation; the room check stores
 * its limit in p. The shared failure exit sits in an if (0) block and the pool release is written out at each exit,
 * since moving or factoring either changes the layout. */
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Entry {
    unsigned flags;
    u8 b4;
    u8 kind;
    char pad6[0x16];
    struct Entry *next;
} Entry;

typedef struct Node {
    u8 index;
    void *data;
    int pad8;
    struct Node *next;
} Node;

typedef struct Pool {
    u16 *base;
    u16 *cur;
    int failed;
} Pool;

typedef struct Ctx {
    char pad[0x24];
    void *x24;
} Ctx;

typedef struct Req { char data[0x30]; } Req;

int func_004C86E0(void *, int);
int func_004C8438(Ctx *, Entry **, u16 *, void *);
void func_004C9428(Req *, int, int *);
int func_004C80E0(Ctx *, Entry **, u16 *, void *, void *);
int func_004C0D00(Ctx *, u16 *, int, Node **);
int func_004C8ED0(u16 *);
void func_004C8BB0(Ctx *, Node *);
void func_004C8B50(Ctx *, Entry *);
void *func_004C8C20(Ctx *, int);
void func_004C8C38(Ctx *, void *);
void *func_004C3E98(void *, int, unsigned);
void *func_004C4070(void *, const void *, unsigned);
int func_004C8718(Ctx *, u16 *, int, u16 *, Entry *);
int func_004C8D08(const u16 *, const u16 *);

int func_004C5EC0(Ctx *ctx, u16 *text, int *values, Entry **out, Entry *src)
{
    Req req;
    Pool pool[5];
    Entry *list2;
    Entry *list1;
    Node *nodes;
    Entry *marker;
    u16 *tmp2;
    int key;
    Node *node;
    u16 *tmp;
    Entry *prev;
    Entry *e;
    Entry *cur;
    u16 n;
    int rc;
    int i;
    u16 *p;
    u16 *a;
    u16 *b;

    list1 = 0;
    list2 = 0;
    key = func_004C86E0(ctx->x24, 1);
    marker = 0;
    if (!key)
        return 0x8000050B;
    rc = func_004C8438(ctx, &list2, text, 0);
    if (rc < 0) {
        func_004C8B50(ctx, list2);
        return rc;
    }
    func_004C9428(&req, key, values);
    rc = func_004C80E0(ctx, &list1, text, 0, &req);
    if (rc < 0) {
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        return rc;
    }
    nodes = 0;
    rc = func_004C0D00(ctx, text, key, &nodes);
    if (rc < 0) {
        func_004C8BB0(ctx, nodes);
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        return rc;
    }
    i = func_004C8ED0(text);
    node = nodes;
    while (node) {
        Node *next;
        void *data = node->data;
        if (node->index < i) {
            rc = func_004C80E0(ctx, &list1, text + node->index, data, values);
            if (rc < 0)
                goto fail;
            rc = func_004C8438(ctx, &list2, text + node->index, data);
            if (rc < 0)
                goto fail;
        }
        next = node->next;
        func_004C8C38(ctx, data);
        func_004C8C38(ctx, node);
        node = next;
    }
    if (!src) {
        if (!list1) {
            *out = list2;
        } else {
            *out = list1;
            func_004C8B50(ctx, list2);
        }
        return 0;
    }
    tmp = func_004C8C20(ctx, 0x74);
    if (!tmp) {
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        return 0x8000030B;
    }
    tmp2 = func_004C8C20(ctx, 0x74);
    if (!tmp2) {
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        func_004C8C38(ctx, tmp);
        return 0x8000030B;
    }
    func_004C3E98(pool, 0, sizeof(pool));
    pool[0].failed = 1;
    pool[0].base = func_004C8C20(ctx, 0x800);
    if (pool[0].base) {
        pool[0].cur = pool[0].base;
        pool[0].failed = 0;
    }
    cur = func_004C8C20(ctx, 0x20);
    if (!cur) {
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        func_004C8C38(ctx, tmp);
        func_004C8C38(ctx, tmp2);
        if (pool[0].base)
            func_004C8C38(ctx, pool[0].base);
        return 0x8000030B;
    }
    if (0) {
fail:
        func_004C8BB0(ctx, node);
        func_004C8B50(ctx, list1);
        func_004C8B50(ctx, list2);
        return rc;
    }
    func_004C4070(cur, src, 0x1C);
    cur->next = list1;
    list1 = cur;
    prev = 0;
    for (cur = list1; cur; cur = cur->next)
        prev = cur;
    prev->next = list2;
    list2 = 0;

    prev = 0;
    cur = list1;
    while (cur) {
        rc = func_004C8718(ctx, tmp, 0x74, text, cur);
        if (rc < 0) {
            func_004C8B50(ctx, list1);
            func_004C8B50(ctx, list2);
            func_004C8C38(ctx, tmp);
            func_004C8C38(ctx, tmp2);
            { Pool *q = pool; u16 *b; i = 0; do { if (i >= 5) break; i++; b = q->base; q++; if (!b) break; func_004C8C38(ctx, b); } while (1); }
            return rc;
        }
        if (((cur->flags & 0x100000) && (u8)(cur->kind - 11) < 6 && func_004C8ED0(tmp) >= 0x20) || rc == 0) {
            if (prev) {
                prev->next = cur->next;
                func_004C8C38(ctx, cur);
                cur = prev->next;
            } else {
                list1 = cur->next;
                func_004C8C38(ctx, cur);
                cur = list1;
            }
            continue;
        }
        rc = 0;
        n = func_004C8ED0(tmp);
        for (i = 0; i < 5 && (p = pool[i].base); i++) {
            for (; p < pool[i].cur; p += *p + 1) {
                if (*p == n) {
                    a = tmp;
                    b = p + 1;
                    while (*a != 0 && *a == *b) {
                        a++;
                        b++;
                    }
                    if (*a == 0) {
                        rc = 1;
                        break;
                    }
                }
                if (*p == 0)
                    break;
            }
            if (rc)
                break;
        }
        if (!rc) {
          if (marker) {
            for (e = marker; e != cur; e = e->next) {
                rc = func_004C8718(ctx, tmp2, 0x74, text, e);
                if (rc < 0) {
                    func_004C8B50(ctx, list1);
                    func_004C8B50(ctx, list2);
                    func_004C8C38(ctx, tmp);
                    func_004C8C38(ctx, tmp2);
                    { Pool *q = pool; u16 *b; i = 0; do { if (i >= 5) break; i++; b = q->base; q++; if (!b) break; func_004C8C38(ctx, b); } while (1); }
                    return rc;
                }
                if (func_004C8D08(tmp2, tmp) == 0) {
                    prev->next = cur->next;
                    func_004C8C38(ctx, cur);
                    cur = prev;
                    break;
                }
            }
        } else {
            rc = 0;
            if (!pool[0].failed) {
                i = 0;
                while (i < 4 && pool[i + 1].base)
                    i++;
                p = pool[i].base + 0x400;
                if (p >= pool[i].cur + n + 1) {
                    rc = 1;
                } else if (i != 4) {
                    i++;
                    if (!pool[i].failed) {
                        pool[i].failed = 1;
                        p = func_004C8C20(ctx, 0x800);
                        pool[i].base = p;
                        if (p) {
                            rc = 1;
                            pool[i].cur = p;
                            pool[i].failed = 0;
                        }
                    }
                }
            }
            if (!rc) {
                if (!marker)
                    marker = cur;
            } else {
                p = pool[i].cur;
                a = tmp;
                *p++ = n;
                while (*a)
                    *p++ = *a++;
                pool[i].cur += n + 1;
            }
          }
        } else {
            prev->next = cur->next;
            func_004C8C38(ctx, cur);
            cur = prev;
        }
        prev = cur;
        cur = cur->next;
    }
    func_004C8C38(ctx, tmp);
    func_004C8C38(ctx, tmp2);
    { Pool *q = pool; u16 *b; i = 0; do { if (i >= 5) break; i++; b = q->base; q++; if (!b) break; func_004C8C38(ctx, b); } while (1); }
    *out = list1;
    return 0;
}
