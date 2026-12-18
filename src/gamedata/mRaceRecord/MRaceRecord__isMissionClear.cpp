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
extern "C" s32 func_00431328(s32, s32, s32, s32);
extern "C" s32 func_00431C60(const char *);
extern "C" char *func_005A6AB0(char *, const char *, s32) throw();
extern "C" s32 newlib__atoi(const char *) throw();
extern "C" s32 func_0057F260(const char *) throw();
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

extern "C" void MRaceRecord__isMissionClear(void **arg0, void *arg1, s32 n, Obj **arg3) {
    Str s;
    union { char buf[64]; H h; } u;
    if (n > 0) {
        Obj *o = *arg3;
        VE *ve = (VE *)(o->vt + 0x18);
        ve->fn(&s, (char *)o + ve->d);
        const char *cs = c_str(&s);
        release(&s);
        s32 style = 0;
        if (n >= 2) {
            Obj *o = arg3[1];
            VE *ve = (VE *)(o->vt + 0x18);
            ve->fn(&s, (char *)o + ve->d);
            style = func_00431C60(c_str(&s));
            release(&s);
        }
        char *buf = u.buf;
        func_005A6AB0(buf, cs, 64);
        s32 len = func_0057F260(buf);
        s32 first = 1;
        s32 second = 40;
        for (s32 i = 0; i < len; i++) {
            char *p = buf + i;
            if (*p == ',') {
                *p = 0;
                first = newlib__atoi(buf);
                second = newlib__atoi(p + 1);
                break;
            }
        }
        mRaceRecord__initHandleFromCast(buf, arg1);
        adhoc__boxInt(&s, (void *)(func_00431328(((H *)buf)->p->i10, style, first, second) != 0));
        if ((void *)arg0 != (void *)&s) {
            void *nv = s.p;
            if (nv != 0) RefCounter__retain(nv);
            if (*arg0 != 0) RefCounter__release(*arg0);
            *arg0 = nv;
        }
        HInt__dtor(&s, 2);
        mRaceRecordHandle__destroy(buf, 2);
    }
}
