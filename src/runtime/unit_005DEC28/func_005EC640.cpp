/* compiler: ee-gcc2.96-stl */
/* func_005EC640: vector<Value, GameAlloc>::operator=(const vector &) (SGI STL stl_vector.h, vector.h) */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>
extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void adhoc__deallocateAligned(void *p, int size, int align, const char *name);
extern "C" void *HObject__tf(void);
struct RefObject;
extern "C" void RefCounter__retain(RefObject *), RefCounter__release(RefObject *);
struct Value {
    RefObject *p;
    Value(const Value &) __asm__("func_00309360");
    ~Value() __asm__("func_00309378");
    Value &operator=(const Value &other) {
        if (this != &other) {
            RefObject *next = other.p;
            if (next) RefCounter__retain(next);
            if (p) RefCounter__release(p);
            p = next;
        }
        return *this;
    }
};
struct TypeInfo { const char *name; };
template <class T> struct TypeTag;
template <class T>
class GameAlloc {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef GameAlloc<U> other; };
    GameAlloc() throw() {}
    GameAlloc(const GameAlloc &) throw() {}
    template <class U> GameAlloc(const GameAlloc<U> &) throw() {}
    ~GameAlloc() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return (T *)adhoc__allocateAligned(n * sizeof(T), 4, ((TypeInfo *)TypeTag<T>::tf())->name);
    }
    void deallocate(T *p, size_type n) {
        adhoc__deallocateAligned(p, n * sizeof(T), 4, ((TypeInfo *)TypeTag<T>::tf())->name);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
template <> struct TypeTag<Value> { static void *tf() { return HObject__tf(); } };
typedef vector<Value, GameAlloc<Value> > ValueVector;
template ValueVector &ValueVector::operator=(const ValueVector &);
