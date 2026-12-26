/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

typedef int s32;
typedef char u8;
extern "C" void func_00575DA0(int p) throw();
extern "C" void *func_00575E60(int align, unsigned size);

template <class T>
class PlainAlloc {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef PlainAlloc<U> other; };
    PlainAlloc() throw() {}
    PlainAlloc(const PlainAlloc &) throw() {}
    template <class U> PlainAlloc(const PlainAlloc<U> &) throw() {}
    ~PlainAlloc() throw() {}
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

extern char D_006950D8[];
/* a 64-bit stamp returned in a register by the owner (func_001CD840); bits 32..48 name the file */
struct Stamp {
    long long v;
    int id() const { return (int)(v >> 32) & 0x1FFFF; }
};
struct Self {
    char pad0[0x78];
    char name[0x20];
    Stamp stamp() __asm__("func_001CD840");
};
struct Src { char pad0[0xF8]; vector<u8, PlainAlloc<u8> > v; };
extern "C" void func_0057DA20(char *, const char *, ...);
extern "C" s32 func_001CF400(Self *, void *);
extern "C" s32 func_001D0678(Self *, Src *);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
extern "C" void func_001D4D10(u8 *, s32, s32, s32, float, float);
extern "C" s32 func_001CCEC8(Self *, void *, u8 *, s32, s32);

extern "C" s32 func_001D0698(Self *self, void *arg1, Src *src, s32 arg3) {
    Stamp t = self->stamp();
    func_0057DA20(self->name, D_006950D8, t.id());
    if (!func_001CF400(self, arg1)) return 1;
    vector<u8, PlainAlloc<u8> > v((size_t)func_001D0678(self, src));
    u8 *p = v.begin();
    s32 n = (v.end() - p) - 8;
    func_005A4724(p + 8, src->v.begin(), src->v.end() - src->v.begin());
    func_001D4D10(p, n, 0, 1, 0x1.4f0328p-1f, 0x1.61f968p-2f);
    return func_001CCEC8(self, arg1, v.begin(), v.end() - v.begin(), arg3) == 0;
}
