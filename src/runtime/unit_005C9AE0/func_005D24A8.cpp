/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
extern "C" void func_00575DA0(int p) throw();
extern "C" void *func_00575E60(int heap, int size);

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

extern "C" u16 *stl__vector__fill_n_005C7068(u16 *, unsigned int, const u16 &) throw();
template <> inline u16 *fill_n(u16 *p, unsigned int n, const u16 &v) throw() { return stl__vector__fill_n_005C7068(p, n, v); }
typedef vector<u16, PlainAlloc<u16> > Vec;
// Provisional layout: physical indices at or above the boundary skip a gap.
struct RingRange {
    u32 boundary;
    u32 gap;
};
extern "C" float func_00579548(void *);
// Maps between physical positions and the dense indices used to shuffle the ring.
static inline u32 wrap(u32 index, const RingRange &range)
{
    return index < range.boundary ? index : index + range.gap;
}

static inline u32 denseCount(u32 physical, const RingRange &range)
{
    return physical < range.boundary ? physical : physical - range.gap;
}

// Build the swap indices in a temporary SGI vector, as in func_005D2900.
extern "C" void func_005D24A8(void *context, u32 physicalCount, void *randomState,
                              void (*swap)(void *, u32, u32), const RingRange &range)
{
    const u32 count = denseCount(physicalCount, range);

    Vec indices(count - 1);
    const u32 last = count - 1;
    for (u32 k = last; k != 0; --k)
        indices[k - 1] = (u16)(int)(func_00579548(randomState) * (float)(k + 1));

    for (u32 i = 1; i < count; ++i)
        swap(context, wrap(i, range), wrap(indices[i - 1], range));
}
