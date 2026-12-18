/* compiler: ee-gcc2.96-no-strict-aliasing */
/* basic_string<char>::replace(size_type pos, size_type n1, size_type n2, char c)
 * (gcc 2.96 libstdc++ v2, std/bastring.cc), with the library's inline helpers nested as in
 * bastring.h: check_realloc, Rep::create/frob_size/operator new, Rep::copy/move, Rep::set (the
 * character by value) -> string_char_traits<char>::set (by reference: Rep::set's copy lives in a
 * stack slot stored before each func_005A48D8, which only C++ references reproduce), repup and
 * Rep::release/operator delete, over the engine's tagged allocator. Returns *this. */
typedef unsigned int u32;

struct Heap { const char *name; };
struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; };

extern "C" struct Heap *typeInfo__Char(void);
extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void adhoc__deallocateAligned(void *ptr, int size, int align, const char *name);
extern "C" void *memcpy(void *dst, const void *src, u32 n);
extern "C" void *memmove(void *dst, const void *src, u32 n);
extern "C" void *func_005A48D8(void *dst, int c, u32 n);

static inline char *rep_data(struct StringRep *r) { return (char *)(r + 1); }
static inline struct StringRep *rep(struct String *str) { return (struct StringRep *)str->dat - 1; }

static inline u32 frob_size(u32 s) {
    u32 i = 16;
    while (i < s)
        i *= 2;
    return i;
}

static inline void *rep_new(u32 n) {
    return adhoc__allocateAligned(n, 4, typeInfo__Char()->name);
}

static inline void rep_delete(struct StringRep *p, u32 n) {
    adhoc__deallocateAligned(p, n, 4, typeInfo__Char()->name);
}

static inline struct StringRep *create(u32 extra) {
    struct StringRep *p;
    extra = frob_size(extra + 1);
    p = (struct StringRep *)rep_new(sizeof(struct StringRep) + extra);
    p->res = extra;
    p->ref = 1;
    p->selfish = 0;
    return p;
}

static inline void rep_copy(struct StringRep *r, u32 pos, const char *s, u32 n) {
    if (n)
        memcpy(rep_data(r) + pos, s, n);
}

static inline void rep_move(struct StringRep *r, u32 pos, const char *s, u32 n) {
    if (n)
        memmove(rep_data(r) + pos, s, n);
}

static inline void release(struct StringRep *r) {
    if (--r->ref == 0)
        rep_delete(r, sizeof(struct StringRep) + r->res);
}

static inline void repup(struct String *str, struct StringRep *p) {
    release(rep(str));
    str->dat = rep_data(p);
}

static inline int excess_slop(u32 s, u32 r) {
    return 2 * (s <= 16 ? 16 : s) < r;
}

static inline int check_realloc(struct String *str, u32 s) {
    s += 1;
    rep(str)->selfish = 0;
    return rep(str)->ref > 1 || s > rep(str)->res || excess_slop(s, rep(str)->res);
}

/* string_char_traits<char>::set takes the character by reference */
static inline char *traits_set(char *s1, const char &c, u32 n) {
    return (char *)func_005A48D8(s1, c, n);
}

static inline void rep_set(struct StringRep *r, u32 pos, const char c, u32 n) {
    traits_set(rep_data(r) + pos, c, n);
}

extern "C" struct String *func_005CB368(struct String *str, u32 pos, u32 n1, u32 n2, char c) {
    const u32 len = rep(str)->len;
    u32 newlen;

    if (n1 > len - pos)
        n1 = len - pos;
    newlen = len - n1 + n2;

    if (check_realloc(str, newlen)) {
        struct StringRep *p = create(newlen);
        rep_copy(p, 0, str->dat, pos);
        rep_copy(p, pos + n2, str->dat + pos + n1, len - (pos + n1));
        rep_set(p, pos, c, n2);
        repup(str, p);
    } else {
        rep_move(rep(str), pos + n2, str->dat + pos + n1, len - (pos + n1));
        rep_set(rep(str), pos, c, n2);
    }
    rep(str)->len = newlen;
    return str;
}
