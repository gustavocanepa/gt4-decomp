/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Name { const char *name; };
struct Arr { char *s[4]; };
struct Elem { s32 pad0; Arr arr; char pad14[0x10]; };
struct Vec { s32 pad0; Elem *start; Elem *finish; Elem *eos; };
struct Self { char pad0[4]; void *vt; char pad8[0x40]; Vec v; };

extern void *mOSKeyboard__vtable;
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__dtor(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" Name *typeInfo__mOSKeyboard__Key(void);

static inline void str_release(char *p) {
    Rep *q = (Rep *)(p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline void destroy_elem(Elem *e) {
    if ((char *)e + 4 != 0) {
        char *p = (char *)e + 0x14;
        char *m = (char *)e + 4;
        while (m != p) {
            p -= 4;
            str_release(*(char **)p);
        }
    }
}

extern "C" void mOSKeyboard__dtor(Self *self, s32 flag) {
    self->vt = &mOSKeyboard__vtable;
    Vec *v = &self->v;
    Elem *first = v->start;
    Elem *last = v->finish;
    Elem **pf = &first;
    for (Elem *e = *pf; e != last; ++e) {
        destroy_elem(e);
    }
    Elem *st = v->start;
    s32 n = v->eos - st;
    if (st != 0) {
        adhoc__deallocateAligned(st, n * sizeof(Elem), 4, typeInfo__mOSKeyboard__Key()->name);
    }
    RefCounter__dtor(self, 0);
    if (flag & 1) {
        adhoc__deallocateAligned(self, 0x68, 4, "RefCounter");
    }
}
