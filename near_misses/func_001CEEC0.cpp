/* compiler: ee-gcc2.96-stl */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (single-use bool failed; key read before the early return; free status() helper taking the result by address). Rewritten naturally it is 93 of 168 instructions off. Not part of the build. */
/* Loads entry idx of a saved block: after func_001CE9D0 validates the source, reads
   (sink size + 0x47) & ~0x3F bytes at offset idx * size + 0x40 into a vector<char>,
   decrypts it in place (MT keyed with key + idx over the whole buffer, then a second MT
   keyed with key ^ hdr[0] combined with a one-word LCG seeded with hdr[1] over the
   payload), checks the payload checksum against hdr[1] and hands the payload to the
   sink's slot-5 method. Returns 1 on a read failure, 2 on a checksum mismatch.
   The one-word Rng is constructed by func_005792E8 (its only store is the seed); as a
   one-word object it lives in a register until its address is needed, so its stack slot
   is the one the inlined uninitialized_fill_n frame used before it (sp+0x80). */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

typedef int s32;
typedef unsigned int u32;
extern "C" void func_00575DA0(int p) throw();
extern "C" void *func_00575E60(int heap, int size);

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
typedef vector<char, PlainAlloc40<char> > Blob;

struct Result { int value; };
static inline int status(const Result *const x) { return x->value; }

struct Rng { u32 s; Rng(u32 seed) __asm__("func_005792E8"); };
struct MT { char b[0x9D0]; };
extern "C" u32 func_00579330(Rng *);
extern "C" void func_00579420(MT *, s32);
extern "C" u32 func_005794C0(MT *);
extern "C" u32 func_00572C90(void *, u32);
extern "C" void func_001D4BA0(void *, s32, MT *);

class Source {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual s32 failed();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual s32 read(char *name, void *data, u32 size, s32 offset);
};
class Sink {
public:
    virtual void v0();
    virtual u32 size();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual s32 load(void *data);
};
struct Ctx { char pad[0x81CC]; s32 key; };

extern "C" Result func_001CE9D0(void *, Source *, Ctx *, s32);
extern "C" char *func_001CE460(void *, char *) throw();

extern "C" s32 func_001CEEC0(void *self, Source *src, Ctx *ctx, Sink *dst, s32 idx) {
    Result r = func_001CE9D0(self, src, ctx, 0);
    if (status(&r)) return r.value;
    char name[0x50];
    func_001CE460(self, name);
    s32 key = ctx->key;
    if (idx < 0) return 0;
    u32 size = dst->size();
    Blob blob((Blob::size_type)((size + 0x47) & ~0x3F));
    u32 *hdr = (u32 *)blob.begin();
    src->read(name, hdr, blob.size(), idx * blob.size() + 0x40);
    bool failed = src->failed();
    if (failed) return 1;
    MT mt;
    u32 *data = hdr + 2;
    func_00579420(&mt, key + idx);
    func_001D4BA0(blob.begin(), blob.size(), &mt);
    func_00579420(&mt, key ^ hdr[0]);
    Rng rng(hdr[1]);
    u32 cnt = (blob.size() - 8) >> 2;
    for (u32 i = 0; i < cnt; i++) {
        u32 w = func_005794C0(&mt);
        data[i] = (data[i] + func_00579330(&rng)) ^ w;
    }
    if (hdr[1] != func_00572C90(data, size)) return 2;
    dst->load(data);
    return 0;
}
