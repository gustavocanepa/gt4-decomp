/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Rep { int len, cap, ref, sel; };
struct Str { char *p; char pad[12]; };
struct Info { char pad[12]; int count; };
struct Holder { char pad[16]; Info *info; };
struct Heap { const char *name; };
extern Rep D_00659FA8;
extern "C" void mFavorite__initHandleFromCast(void *) throw();
extern "C" void mFavoriteHandle__destroy(void *, int) throw();
extern "C" void hArray__allocateHandle_002EFC48(void *, int);
extern "C" void **HArray__operator_index(void *, int);
extern "C" int func_00430528(void *, int);
extern "C" int func_00447CA0(int, char *);
extern "C" char *func_005C2560(Rep *);
extern "C" int func_0057F260(const char *) throw();
extern "C" void *func_005C2630(void *, unsigned int, unsigned int, const char *, unsigned int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" Heap *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" void hArrayHandle__destroy(void *, int);
static inline void release(Str *s) {
    Rep *r = (Rep *)(s->p - 16);
    if (--r->ref == 0) {
        int size = r->cap + 16;
        adhoc__deallocateAligned(r, size, 4, typeInfo__Char()->name);
    }
}
extern "C" void MFavorite__buildLabelList(void **arg0) {
    void *arr[4];
    char text[0x40];
    void *value[4];
    Str str;
    int i = 0;
    mFavorite__initHandleFromCast(arr);
    Info *info = ((Holder *)arr[0])->info;
    mFavoriteHandle__destroy(arr, 2);
    int count = info->count;
    hArray__allocateHandle_002EFC48(arr, count);
    for (; i < count; i++) {
        func_00447CA0(func_00430528(info, i), text);
        void **dest = HArray__operator_index(arr, i);
        char *pt = text;
        void **pv = value;
        Str *s = &str;
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel) d = func_005C2560(r);
        else { d = (char *)(r + 1); r->ref++; }
        s->p = d;
        func_005C2630(s, 0, -1, pt, func_0057F260(pt));
        hString__allocateHandle(value, s);
        if (dest != value) {
            void *n = *pv;
            if (n) RefCounter__retain(n);
            void *old = *dest;
            if (old) RefCounter__release(old);
            *dest = n;
        }
        hStringHandle__destroy(pv, 2);
        release(s);
    }
    if (arg0 != arr) {
        void *n = arr[0];
        if (n) RefCounter__retain(n);
        void *old = *arg0;
        if (old) RefCounter__release(old);
        *arg0 = n;
    }
    hArrayHandle__destroy(arr, 2);
}
