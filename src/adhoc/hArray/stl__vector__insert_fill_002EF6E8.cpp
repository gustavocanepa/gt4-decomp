/* compiler: ee-gcc2.96-stl */
/* SGI STL (include/stl/stl_vector.h) instantiated by tools/stl_vector.py: vector<int, GameAlloc> insert_fill */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void adhoc__deallocateAligned(void *p, int size, int align, const char *name);

/* gcc 2.96's type_info: the name first, the vtable pointer after it */
struct TypeInfo {
    const char *name;
};

/* typeid(T).name() without typeid: the game's own __tf getter */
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

struct Elem { int p; Elem() __asm__("func_0030BB18"); Elem(const Elem &); ~Elem() __asm__("func_00309378"); };
extern "C" void *HObject__tf(void);
template <> struct TypeTag<Elem> { static void *tf() { return HObject__tf(); } };
typedef vector<Elem, GameAlloc<Elem> > Vec;



template <> Elem *__uninitialized_copy_aux(const Elem *, const Elem *, Elem *, __false_type) __asm__("func_005EC5E0");
struct D_00661688 {
 int f0;
 D_00661688(const D_00661688 &) __asm__("func_0030A6B0");
 virtual ~D_00661688();
};
struct hArray__vtable : D_00661688 {
 int pad8[2];
 Vec items;
 int count;
 hArray__vtable(const hArray__vtable &) __asm__("func_002EF6E8");
 virtual ~hArray__vtable();
};
hArray__vtable::hArray__vtable(const hArray__vtable &src): D_00661688(src), items(src.items), count(0) {}
