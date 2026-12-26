/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;
extern "C" void func_00575DA0(int p) throw();
extern "C" void *func_00575E60(int align, unsigned size);

template <class T>
class PlainAlloc40 {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef PlainAlloc40<U> other; };
    PlainAlloc40() throw() {}
    PlainAlloc40(const PlainAlloc40 &) throw() {}
    template <class U> PlainAlloc40(const PlainAlloc40<U> &) throw() {}
    ~PlainAlloc40() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return n == 0 ? 0 : (T *)func_00575E60(0x40, n * sizeof(T));
    }
    void deallocate(T *p, size_type n) {
        func_00575DA0((int)p);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};


struct Result { int value; };
static inline int status(const Result *const x) { return x->value; }
typedef unsigned long long u64;
typedef vector<char, PlainAlloc40<char> > Buf;
struct Strm;
extern "C" Result func_001D42E0(Buf *, Strm *, const char *) throw();
extern "C" const char *func_001D4500(void) throw();
extern "C" int func_0057F238(const char *, const char *) throw();
extern "C" int func_0057DA20(char *, const char *, ...);
extern "C" void *func_00430D20(char *, char *);
extern "C" int func_00430C50(void *);
extern "C" void func_00430A58(void *, int, int);
extern char *D_00622F4C;
extern char D_0068BB20[];
extern char D_00695468[];
extern char D_00695448[];
extern char D_006954F0[];
extern char D_006954F8[];
extern char D_00695500[];
static inline int mul(int v, int stride) { return v * stride; }

extern "C" int func_001D4698(Strm *st) {
    Buf v;
    Result res = func_001D42E0(&v, st, func_001D4500());
    if (status(&res)) return res.value;
    int a = 1;
    int b = 1;
    if (func_0057F238(D_0068BB20, D_00695468) == 0) {
        char *base = v.begin();
        int off = mul(~*(int *)(v.begin() + 0x70), 0x204) + 0x170;
        off += mul(~*(int *)(v.begin() + 0x74), 0x44);
        for (int i = 0; i < 2; i++) {
            for (int j = 7; j >= 0; j--) {
                if ((char)~*(u8 *)(base + off) < 0) {
                    if (i == 0) a = 0;
                    else b = 0;
                }
                off += 0x154;
            }
        }
    } else {
        int o = func_0057F238(D_0068BB20, D_00695448) != 0 ? 0x34 : 0x54;
        int stride = 0x2E0;
        int p = o + (int)v.begin();
        for (int i = 0; i < 0x30; i++) {
            char c = *(char *)(p + i * stride);
            if (i < 6) { if (c <= 0) a = 0; }
            if (i < 0x19) { if (c <= 0) b = 0; }
        }
    }
    if (!a && !b) return 6;
    for (int k = 0; k < (b ? 2 : 1); k++) {
        for (int n = 0; n < 0x10; n++) {
            char name[16];
            func_0057DA20(name, D_006954F0, k == 0 ? D_006954F8 : D_00695500, n + 1);
            void *x = func_00430D20(D_00622F4C + 0x13E28, name);
            if (!func_00430C50(x)) func_00430A58(x, 1, 0xC);
        }
    }
    return 0;
}
