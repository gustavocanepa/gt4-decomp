/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct Handle {
    s32 p;
    char pad[0xC];
};

struct VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, const char *, s32);
};

/* Layout backed by config/class_layout.json, include/gt4/*.h, and bastring.h:
 *   VObj: stream vtable slot 51 (0x198 / 8) is write(const void *buf, s32 count)
 *   Rep: GCC 2.96 basic_string header at p - sizeof(Rep)
 */
struct VObj {
    char pad[4];
    VEntry *vtbl;
};

extern char D_0069DA18[];
extern "C" char *func_005C2560(Rep *r);


extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" struct S00659988 *typeInfo__Char(void);
static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *rep_data(Rep *r) { return (char *)(r + 1); }
static inline s32 str_length(Str *s) { return str_rep(s)->len; }
static inline void str_terminate(Str *s) { rep_data(str_rep(s))[str_length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (str_length(s) == 0) return D_0069DA18;
    str_terminate(s);
    return rep_data(str_rep(s));
}
static inline void release(Str *s) {
    Rep *q = str_rep(s);
    if (--q->ref == 0) { s32 size = q->cap + 0x10; adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name); }
}

extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void hIOHandle__destroy(void *arg0, int arg1) throw();
extern "C" void hIO__initHandleFromCast(void *arg0) throw();
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" Str *adhoc__add0x10ToInput_00314920(s32 arg0);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" struct S00659988 *typeInfo__Char(void);

extern "C" void IO__write(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    Handle o;
    if (arg2 == 1) {
        Handle x;
        Handle *px;
        Str s;
        Str *ps;
        Handle h;
        Handle *ph;
        char *d;
        hIO__initHandleFromCast(&o);
        px = &x;
        hString__initHandleFromCast(px, arg3);
        ps = &s;
        {
            char *sp = adhoc__add0x10ToInput_00314920(px->p)->p;
            Rep *r = (Rep *)sp - 1;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = sp;
                r->ref++;
            }
            ps->p = d;
        }
        {
            VObj *vo = (VObj *)o.p;
            VEntry *e = &vo->vtbl[51];
            void *self = (char *)vo + e->delta;
            const char *c = c_str(&s);
            s32 res = e->fn(self, c, str_length(&s));
            ph = &h;
            adhoc__boxInt(ph, res);
        }
        if ((void *)arg0 != (void *)ph) {
            s32 newVal = ph->p;
            s32 oldVal;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(ph, 2);
        release(&s);
        hStringHandle__destroy(px, 2);
        hIOHandle__destroy(&o, 2);
    } else {
        RefHandle__initEmpty_0030BB18(&o);
        if ((void *)arg0 != (void *)&o) {
            s32 newVal = o.p;
            s32 oldVal;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        RefHandle__destroy_00309378(&o, 2);
    }
}
