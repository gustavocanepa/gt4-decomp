/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 273 of 556 instructions differ (local isolated check). Not part of the build.
 * Separate status, lookup result, length and cursor values; no redundant first-loose test. */
/* Builds the candidate list for a reading. Collects the entries func_004C80E0 and func_004C8438 find
 * for the text and for each node of func_004C0D00, then joins both lists. Without `src` the first
 * non-empty list goes to *out as it is. With `src` a copy of it is put in front, and entries that
 * have no text, are too long, or repeat the text of an earlier entry are removed.
 * Texts already seen are kept in up to five 0x800-byte pools as a length followed by the characters;
 * once no pool has room, later entries are compared with the unstored entries one by one.
 * Returns 0, or a negative error after releasing everything. */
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
    Entry *more;
    Entry *entries;
    Node *nodes;
    Entry *first_loose;
    u16 *other_text;
    int key;
    Node *node;
    u16 *entry_text;
    Entry *prev;
    Entry *e;
    Entry *cur;
    u16 n;
    int rc;
    int stored;
    int found;
    int text_length;
    int i;
    u16 *p;
    u16 *from;
    u16 *to;

    entries = 0;
    more = 0;
    first_loose = 0;
    key = func_004C86E0(ctx->x24, 1);
    if (!key)
        return 0x8000050B;
    rc = func_004C8438(ctx, &more, text, 0);
    if (rc < 0) {
        func_004C8B50(ctx, more);
        return rc;
    }
    func_004C9428(&req, key, values);
    rc = func_004C80E0(ctx, &entries, text, 0, &req);
    if (rc < 0) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        return rc;
    }
    nodes = 0;
    rc = func_004C0D00(ctx, text, key, &nodes);
    if (rc < 0) {
        func_004C8BB0(ctx, nodes);
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        return rc;
    }
    text_length = func_004C8ED0(text);
    node = nodes;
    while (node) {
        Node *next;
        void *data = node->data;
        if (node->index < text_length) {
            rc = func_004C80E0(ctx, &entries, text + node->index, data, values);
            if (rc < 0) {
                func_004C8BB0(ctx, node);
                func_004C8B50(ctx, entries);
                func_004C8B50(ctx, more);
                return rc;
            }
            rc = func_004C8438(ctx, &more, text + node->index, data);
            if (rc < 0) {
                func_004C8BB0(ctx, node);
                func_004C8B50(ctx, entries);
                func_004C8B50(ctx, more);
                return rc;
            }
        }
        next = node->next;
        func_004C8C38(ctx, data);
        func_004C8C38(ctx, node);
        node = next;
    }
    if (!src) {
        if (!entries) {
            *out = more;
        } else {
            *out = entries;
            func_004C8B50(ctx, more);
        }
        return 0;
    }
    entry_text = func_004C8C20(ctx, 0x74);
    if (!entry_text) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        return 0x8000030B;
    }
    other_text = func_004C8C20(ctx, 0x74);
    if (!other_text) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        func_004C8C38(ctx, entry_text);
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
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        func_004C8C38(ctx, entry_text);
        func_004C8C38(ctx, other_text);
        if (pool[0].base)
            func_004C8C38(ctx, pool[0].base);
        return 0x8000030B;
    }
    func_004C4070(cur, src, 0x1C);
    cur->next = entries;
    entries = cur;
    prev = 0;
    for (cur = entries; cur; cur = cur->next)
        prev = cur;
    prev->next = more;
    more = 0;

    prev = 0;
    cur = entries;
    while (cur) {
        rc = func_004C8718(ctx, entry_text, 0x74, text, cur);
        if (rc < 0) {
            func_004C8B50(ctx, entries);
            func_004C8B50(ctx, more);
            func_004C8C38(ctx, entry_text);
            func_004C8C38(ctx, other_text);
            for (i = 0; i < 5; i++) {
                if (pool[i].base)
                    func_004C8C38(ctx, pool[i].base);
                else
                    break;
            }
            return rc;
        }
        if (((cur->flags & 0x100000)
             && (cur->kind == 11 || cur->kind == 12 || cur->kind == 13
                 || cur->kind == 14 || cur->kind == 15 || cur->kind == 16)
             && func_004C8ED0(entry_text) >= 0x20)
            || rc == 0) {
            if (prev) {
                prev->next = cur->next;
                func_004C8C38(ctx, cur);
                cur = prev->next;
            } else {
                entries = cur->next;
                func_004C8C38(ctx, cur);
                cur = entries;
            }
            continue;
        }
        found = 0;
        n = func_004C8ED0(entry_text);
        for (i = 0; i < 5 && (p = pool[i].base); i++) {
            for (; p < pool[i].cur; p += *p + 1) {
                if (*p == n) {
                    from = entry_text;
                    to = p + 1;
                    while (*from != 0 && *from == *to) {
                        from++;
                        to++;
                    }
                    if (*from == 0) {
                        found = 1;
                        break;
                    }
                }
                if (*p == 0)
                    break;
            }
            if (found)
                break;
        }
        if (!found) {
            if (first_loose) {
                for (e = first_loose; e != cur; e = e->next) {
                    rc = func_004C8718(ctx, other_text, 0x74, text, e);
                    if (rc < 0) {
                        func_004C8B50(ctx, entries);
                        func_004C8B50(ctx, more);
                        func_004C8C38(ctx, entry_text);
                        func_004C8C38(ctx, other_text);
                        for (i = 0; i < 5; i++) {
                            if (pool[i].base)
                                func_004C8C38(ctx, pool[i].base);
                            else
                                break;
                        }
                        return rc;
                    }
                    if (func_004C8D08(other_text, entry_text) == 0) {
                        prev->next = cur->next;
                        func_004C8C38(ctx, cur);
                        cur = prev;
                        break;
                    }
                }
            } else {
                stored = 0;
                if (!pool[0].failed) {
                    u16 *end;
                    i = 0;
                    while (i < 4 && pool[i + 1].base)
                        i++;
                    end = pool[i].base + 0x400;
                    if (end >= pool[i].cur + n + 1) {
                        stored = 1;
                    } else if (i != 4) {
                        i++;
                        if (!pool[i].failed) {
                            pool[i].failed = 1;
                            pool[i].base = func_004C8C20(ctx, 0x800);
                            if (pool[i].base) {
                                stored = 1;
                                pool[i].cur = pool[i].base;
                                pool[i].failed = 0;
                            }
                        }
                    }
                }
                if (!stored) {
                    first_loose = cur;
                } else {
                    u16 *dest = pool[i].cur;
                    const u16 *src_text = entry_text;
                    *dest++ = n;
                    while (*src_text)
                        *dest++ = *src_text++;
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
    func_004C8C38(ctx, entry_text);
    func_004C8C38(ctx, other_text);
    for (i = 0; i < 5; i++) {
        if (pool[i].base)
            func_004C8C38(ctx, pool[i].base);
        else
            break;
    }
    *out = entries;
    return 0;
}
