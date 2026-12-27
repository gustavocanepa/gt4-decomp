/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

/* Builds the candidate list for a reading. Collects the entries func_004C80E0 and func_004C8438 find
 * for the text and for each node of func_004C0D00, then joins both lists. Without `src` the first
 * non-empty list goes to *out as it is. With `src` a copy of it is put in front, and entries that
 * have no text, are too long, or repeat the text of an earlier entry are removed.
 * Texts already seen are kept in up to five 0x800-byte pools as a length followed by the characters;
 * once no pool has room, later entries are compared with the unstored entries one by one.
 * Returns 0, or a negative error after releasing everything. */
typedef unsigned short u16;

#define TEXT_SIZE 0x74       /* bytes */
#define POOL_COUNT 5
#define POOL_SIZE 0x800      /* bytes */
#define NO_MEMORY 0x8000030B

/* Texts already seen, each stored as its length followed by its characters. Names are inferred. */
struct TextPool {
    u16 *base;
    u16 *cur;
    int failed;
};

void *func_004C3E98(void *, int, unsigned);
void *func_004C4070(void *, const void *, unsigned);
unsigned *func_004C86E0(void *, int);
int func_004C8718(struct ConversionContext *, u16 *, unsigned, u16 *, void *);
int func_004C8D08(const u16 *, const u16 *);
int func_004C8ED0(u16 *);
void func_004C9428(unsigned *, unsigned *, unsigned *);

int func_004C5EC0(ConversionContext *ctx, u16 *text, unsigned *values, struct Candidate **out,
                  struct CandidateRecord *src)
{
    unsigned allowed[10];
    struct TextPool pool[POOL_COUNT];
    struct Candidate *more;
    struct Candidate *entries;
    struct Run *nodes;
    struct Candidate *first_loose;
    u16 *other_text;
    unsigned *key;
    struct Run *node;
    u16 *entry_text;
    struct Candidate *prev;
    struct Candidate *e;
    struct Candidate *cur;
    u16 n;
    int rc;
    int in_pool;
    int i;
    u16 *p;
    u16 *from;
    u16 *to;

    entries = 0;
    more = 0;
    first_loose = 0;
    key = func_004C86E0(ctx->dictionary, 1);
    if (!key)
        return 0x8000050B;
    rc = func_004C8438(ctx, &more, text, 0);
    if (rc < 0) {
        func_004C8B50(ctx, more);
        return rc;
    }
    func_004C9428(allowed, key, values);
    rc = func_004C80E0(ctx, &entries, text, 0, allowed);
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
    i = func_004C8ED0(text);
    node = nodes;
    while (node) {
        struct Run *next;
        struct Prefix *data = node->data;
        if (node->length < i) {
            rc = func_004C80E0(ctx, &entries, text + node->length, data, values);
            if (rc < 0) {
                func_004C8BB0(ctx, node);
                func_004C8B50(ctx, entries);
                func_004C8B50(ctx, more);
                return rc;
            }
            rc = func_004C8438(ctx, &more, text + node->length, data);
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
    entry_text = func_004C8C20(ctx, TEXT_SIZE);
    if (!entry_text) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        return NO_MEMORY;
    }
    other_text = func_004C8C20(ctx, TEXT_SIZE);
    if (!other_text) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        func_004C8C38(ctx, entry_text);
        return NO_MEMORY;
    }
    func_004C3E98(pool, 0, sizeof(pool));
    pool[0].failed = 1;
    pool[0].base = func_004C8C20(ctx, POOL_SIZE);
    if (pool[0].base) {
        pool[0].cur = pool[0].base;
        pool[0].failed = 0;
    }
    cur = func_004C8C20(ctx, sizeof(struct Candidate));
    if (!cur) {
        func_004C8B50(ctx, entries);
        func_004C8B50(ctx, more);
        func_004C8C38(ctx, entry_text);
        func_004C8C38(ctx, other_text);
        if (pool[0].base)
            func_004C8C38(ctx, pool[0].base);
        return NO_MEMORY;
    }
    func_004C4070(cur, src, sizeof(struct CandidateRecord));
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
        rc = func_004C8718(ctx, entry_text, TEXT_SIZE, text, cur);
        if (rc < 0) {
            func_004C8B50(ctx, entries);
            func_004C8B50(ctx, more);
            func_004C8C38(ctx, entry_text);
            func_004C8C38(ctx, other_text);
            for (i = 0; i < POOL_COUNT; i++) {
                if (pool[i].base)
                    func_004C8C38(ctx, pool[i].base);
                else
                    break;
            }
            return rc;
        }
        if (((cur->entry.flags & ENTRY_GENERATED)
             && (cur->entry.payload.generated.kind == 11 || cur->entry.payload.generated.kind == 12 || cur->entry.payload.generated.kind == 13
                 || cur->entry.payload.generated.kind == 14 || cur->entry.payload.generated.kind == 15 || cur->entry.payload.generated.kind == 16)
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
        in_pool = 0;
        n = func_004C8ED0(entry_text);
        for (i = 0; i < POOL_COUNT && (p = pool[i].base); i++) {
            for (; p < pool[i].cur; p += *p + 1) {
                if (*p == n) {
                    from = entry_text;
                    to = p + 1;
                    while (*from != 0 && *from == *to) {
                        from++;
                        to++;
                    }
                    if (*from == 0) {
                        in_pool = 1;
                        break;
                    }
                }
                if (*p == 0)
                    break;
            }
            if (in_pool)
                break;
        }
        if (!in_pool) {
            if (first_loose) {
                for (e = first_loose; e != cur; e = e->next) {
                    rc = func_004C8718(ctx, other_text, TEXT_SIZE, text, e);
                    if (rc < 0) {
                        func_004C8B50(ctx, entries);
                        func_004C8B50(ctx, more);
                        func_004C8C38(ctx, entry_text);
                        func_004C8C38(ctx, other_text);
                        for (i = 0; i < POOL_COUNT; i++) {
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
                in_pool = 0;
                if (!pool[0].failed) {
                    i = 0;
                    while (i < 4 && pool[i + 1].base)
                        i++;
                    p = pool[i].base + POOL_SIZE / sizeof(u16);
                    if (p >= pool[i].cur + n + 1) {
                        in_pool = 1;
                    } else if (i != 4) {
                        i++;
                        if (!pool[i].failed) {
                            pool[i].failed = 1;
                            pool[i].base = func_004C8C20(ctx, POOL_SIZE);
                            if (pool[i].base) {
                                in_pool = 1;
                                pool[i].cur = pool[i].base;
                                pool[i].failed = 0;
                            }
                        }
                    }
                }
                if (!in_pool) {
                    if (!first_loose)
                        first_loose = cur;
                } else {
                    p = pool[i].cur;
                    from = entry_text;
                    *p++ = n;
                    while (*from)
                        *p++ = *from++;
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
    for (i = 0; i < POOL_COUNT; i++) {
        if (pool[i].base)
            func_004C8C38(ctx, pool[i].base);
        else
            break;
    }
    *out = entries;
    return 0;
}
