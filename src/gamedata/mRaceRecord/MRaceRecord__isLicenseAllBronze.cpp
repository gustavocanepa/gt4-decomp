/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; char pad[0xC]; };
struct VE { short d; short i; void (*fn)(Str *, void *); };
struct Obj { char pad[4]; char *vt; };
struct Item { char pad[0x10]; s32 i10; };
struct H { Item *p; char pad[0xC]; };

extern char D_00692A98[];

extern "C" void mRaceRecordHandle__destroy(void *, int) throw();
extern "C" void *mRaceRecord__initHandleFromCast(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" s32 func_00431300(s32, const char *, u8);
extern "C" S00659988 *typeInfo__Char(void);

static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *rep_data(Rep *r) { return (char *)(r + 1); }
static inline s32 str_length(Str *s) { return str_rep(s)->len; }
static inline void str_terminate(Str *s) { rep_data(str_rep(s))[str_length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (str_length(s) == 0) return D_00692A98;
    str_terminate(s);
    return rep_data(str_rep(s));
}
static inline void release(Str *s) {
    Rep *q = str_rep(s);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MRaceRecord__isLicenseAllBronze(void **arg0, void *arg1, s32 n, Obj **arg3) {
    Str s;
    H h;
    if (n > 0) {
        Obj *o = *arg3;
        VE *ve = (VE *)(o->vt + 0x18);
        ve->fn(&s, (char *)o + ve->d);
        const char *cs = c_str(&s);
        release(&s);
        H *ph = &h;
        mRaceRecord__initHandleFromCast(ph, arg1);
        adhoc__boxInt(&s, (void *)(func_00431300(ph->p->i10, cs, 0xB) != 0));
        if ((void *)arg0 != (void *)&s) {
            void *nv = s.p;
            if (nv != 0) RefCounter__retain(nv);
            if (*arg0 != 0) RefCounter__release(*arg0);
            *arg0 = nv;
        }
        HInt__dtor(&s, 2);
        mRaceRecordHandle__destroy(ph, 2);
    }
}
