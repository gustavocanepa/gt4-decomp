/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef long s64;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct VE { short d; short i; void (*fn)(void *, void *); };
struct Obj { char pad[4]; void *vt; };
struct Str { char *p; char pad[0xC]; };

extern "C" void mFavoriteHandle__destroy(void *, int) throw();
extern "C" void mFavorite__initHandleFromCast(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, u32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_004303F8(void *, s64);
extern "C" s32 func_00447BB8(const char *);
extern "C" s32 func_00447C78(const char *);
extern "C" S00659988 *typeInfo__Char(void);
extern char D_00693BE8[];

static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *rep_data(Rep *r) { return (char *)(r + 1); }
static inline s32 str_length(Str *s) { return str_rep(s)->len; }
static inline void str_terminate(Str *s) { rep_data(str_rep(s))[str_length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (str_length(s) == 0) return D_00693BE8;
    str_terminate(s);
    return rep_data(str_rep(s));
}
static inline void release(Str *s) {
    Rep *q = str_rep(s);
    if (--q->ref == 0) { s32 size = q->cap + 0x10; adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name); }
}
extern "C" void MFavorite__append(s32 *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 > 0) {
        Str s;
        Obj *o = *arg3;
        VE *ve = (VE *)((char *)o->vt + 0x18);
        const char *name;
        s32 id;
        s32 r;
        ve->fn(&s, (char *)o + ve->d);
        name = c_str(&s);
        release(&s);
        id = func_00447BB8(name);
        if (id == -1) id = func_00447C78(name);
        mFavorite__initHandleFromCast(&s, arg1);
        r = func_004303F8(*(void **)(s.p + 0x10), id);
        mFavoriteHandle__destroy(&s, 2);
        adhoc__boxInt(&s, (u32)~r >> 31);
        if (arg0 != (s32 *)&s) {
            s32 nv = *(s32 *)&s;
            if (nv != 0) RefCounter__retain(nv);
            if (*arg0 != 0) RefCounter__release(*arg0);
            *arg0 = nv;
        }
        HInt__dtor(&s, 2);
    }
}
