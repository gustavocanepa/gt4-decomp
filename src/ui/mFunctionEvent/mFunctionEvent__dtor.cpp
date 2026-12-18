/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Vec { int unused; int *begin; int *end; int *limit; };
extern char mFunctionEvent__vtable[];
extern char D_00697768[];
extern "C" void mEvent__dtor(void *, int);
extern "C" void hFunctionObjectHandle__destroy(void *, int);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" void *HObject__tf(void);
static inline void destroy(Vec *v) {
    int *sp[4];
    int *first = v->begin;
    int *last = v->end;
    sp[0] = first;
    for (int *p = first; p != last; ++p) RefHandle__destroy_00309378(p, 2);
    int *base = v->begin;
    int count = v->limit - base;
    if (base) adhoc__deallocateAligned(base, count * 4, 4, *(const char **)HObject__tf());
}
extern "C" void mFunctionEvent__dtor(char *self, int flags) {
    *(char **)(self + 4) = mFunctionEvent__vtable;
    destroy((Vec *)(self + 0x24));
    hFunctionObjectHandle__destroy(self + 0x20, 2);
    mEvent__dtor(self, 0);
    if (flags & 1) adhoc__deallocateAligned(self, 0x34, 4, D_00697768);
}
