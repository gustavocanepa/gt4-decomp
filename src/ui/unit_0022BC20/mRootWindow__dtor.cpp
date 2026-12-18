/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };
struct Vec { int pad; char *start, *finish, *eos; };

extern char mRootWindow__vtable[];
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__releaseWeak(void *);
extern "C" void func_005DB760(void *);
extern "C" void *func_005DBBC0(void);
extern "C" void *HSymID__tf(void);
extern "C" void mFBox__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline void member_0(char *m) {
    func_005DB760(m);
    void *p0 = *(void **)(m + 0x4);
    void *r3 = func_005DBBC0();
    adhoc__deallocateAligned(p0, 0xc, 0x4, *(const char **)(r3));
}

extern "C" void mRootWindow__dtor(char *self, s32 deleteFlags) {
    char *p, *e, *s;
    s32 n;
    char *sp[4];
    *(char **)(self + 4) = mRootWindow__vtable;
    str_release((Str *)(self + 0xE0));
    str_release((Str *)(self + 0xDC));
    Vec *v = (Vec *)(self + 0xCC);
    s = v->start;
    e = v->finish;
    p = s;
    sp[0] = s;
    if (s != e) {
        do {
            p += 4;
        } while (p != e);
    }
    n = (v->eos - s) >> 2;
    if (s != 0) adhoc__deallocateAligned(s, n << 2, 4, *(const char **)HSymID__tf());
    if (*(void **)(self + 0xC8) != 0) RefCounter__releaseWeak(*(void **)(self + 0xC8));
    member_0(self + 0xC0);
    mFBox__dtor(self, 0);
    if (deleteFlags & 1) adhoc__deallocateAligned(self, 0xF0, 4, "RefCounter");
}
