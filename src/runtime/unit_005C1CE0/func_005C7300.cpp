/* compiler: ee-gcc2.96-stl */
/* SGI STL partial_sort: handle and unsigned-short sequence key.
   Reproduce with knowledge/recipes/scored_sort.py; public headers: THIRD_PARTY.md. */
#define __introsort_loop func_005C5908
#define __unguarded_partition func_005C7098
#define __partial_sort func_005C7300
#define __insertion_sort func_005C75A0
#define sort_heap func_005C8300
#define __make_heap func_005C8588
#define __adjust_heap func_005C86C0
#define __push_heap func_005C9378
#define __unguarded_linear_insert func_005C8950
#define __unguarded_insertion_sort_aux func_005C7888
#include <stl_algobase.h>
#include <stl_iterator.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <limits.h>
#include <stdlib.h>
#include <stl_tempbuf.h>
#include <stl_alloc.h>
#include <stl_vector.h>
#include <stl_algo.h>

/* Existing game helpers: copy/destroy a handle, then retain/release an object. */
extern "C" void mCarGarageHandle__copyRetained(void *, const void *);
extern "C" void mCarGarageHandle__destroy(void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

struct RefCountedHandle_005C7300 {
    void *object;
    RefCountedHandle_005C7300(const RefCountedHandle_005C7300 &other) {
        mCarGarageHandle__copyRetained(this, &other);
    }
    ~RefCountedHandle_005C7300() { mCarGarageHandle__destroy(this, 2); }
    RefCountedHandle_005C7300 &operator=(const RefCountedHandle_005C7300 &other) {
        if (this != &other) {
            /* Retain first: distinct handles may refer to the same object. */
            void *incomingObject = other.object;
            if (incomingObject) RefCounter__retain(incomingObject);
            if (object) RefCounter__release(object);
            object = incomingObject;
        }
        return *this;
    }
};

struct TypeInfo { const char *name; };
extern "C" void *typeInfo__UnsignedShort();
extern "C" void *adhoc__allocateAligned(int, int, const char *);
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" void *stl__vector__assign_op_005C5790(void *, const void *);
extern "C" bool func_005C97E0(const unsigned short *, const unsigned short *,
                             const unsigned short *, const unsigned short *);

template <class T>
class TaggedSequenceAllocator_005C7300 {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef TaggedSequenceAllocator_005C7300<U> other; };
    TaggedSequenceAllocator_005C7300() throw() {}
    TaggedSequenceAllocator_005C7300(const TaggedSequenceAllocator_005C7300 &) throw() {}
    template <class U> TaggedSequenceAllocator_005C7300(const TaggedSequenceAllocator_005C7300<U> &) throw() {}
    ~TaggedSequenceAllocator_005C7300() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return (T *)adhoc__allocateAligned(n * sizeof(T), 4,
                                 ((TypeInfo *)typeInfo__UnsignedShort())->name);
    }
    void deallocate(T *p, size_type n) {
        adhoc__deallocateAligned(p, n * sizeof(T), 4, ((TypeInfo *)typeInfo__UnsignedShort())->name);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};

struct SequenceKey_005C7300 {
    vector<unsigned short, TaggedSequenceAllocator_005C7300<unsigned short> > values;
    SequenceKey_005C7300 &operator=(const SequenceKey_005C7300 &other) {
        if (this != &other) stl__vector__assign_op_005C5790(this, &other);
        return *this;
    }
};

struct SequenceSortEntry_005C7300 {
    RefCountedHandle_005C7300 handle;
    SequenceKey_005C7300 key;
};
struct SequenceKeyLess_005C7300 {
    /* The original ABI forwards this byte; an empty comparator differs. */
    char state;
    bool operator()(const SequenceSortEntry_005C7300 &a,
                    const SequenceSortEntry_005C7300 &b) const {
        return func_005C97E0(a.key.values.begin(), a.key.values.end(), b.key.values.begin(), b.key.values.end());
    }
};
template void func_005C7300(SequenceSortEntry_005C7300 *, SequenceSortEntry_005C7300 *, SequenceSortEntry_005C7300 *, SequenceSortEntry_005C7300 *, SequenceKeyLess_005C7300);
