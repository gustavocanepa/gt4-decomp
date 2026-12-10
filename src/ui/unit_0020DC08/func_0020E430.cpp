/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

/* Destructor of a reader object (class name unknown): runs clear() (func_0020E640), then the
   members in reverse order: the SGI STL vector with the game's allocator (its _Vector_base
   deallocation is the stack store of _M_start), a basic_string, a member with an out-of-line
   destructor and the first basic_string; deleting when __in_chrg & 1. */
typedef unsigned int u32;

struct TypeInfo {
    const char *name;
};

extern "C" TypeInfo *func_005C1100(void);
extern "C" TypeInfo *func_005C11A8(void);
extern "C" void *func_00326750(int size, int align, const char *name);
extern "C" void func_00326798(void *p, int size, int align, const char *name);
extern "C" void func_005C1628(void *) throw();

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
        return (T *)func_00326750(n * sizeof(T), 4, ((TypeInfo *)TypeTag<T>::tf())->name);
    }
    void deallocate(T *p, size_type n) {
        func_00326798(p, n * sizeof(T), 4, ((TypeInfo *)TypeTag<T>::tf())->name);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};

struct Rep {
    u32 len;
    u32 res;
    u32 ref;
    u32 selfish;
    static void operator delete(void *p, u32 n) { func_00326798(p, n, 4, func_005C11A8()->name); }
    void release() {
        if (--ref == 0)
            operator delete(this, sizeof(Rep) + res);
    }
};

struct String {
    char *dat;
    Rep *rep() const { return (Rep *)dat - 1; }
    ~String() { rep()->release(); }
};

struct Member {
    int f0;
    ~Member() __asm__("func_002F6748");
};

struct Item;
template <> struct TypeTag<Item *> { static void *tf() { return func_005C1100(); } };

struct Reader {
    String name;
    int f4;
    Member member;
    String text;
    vector<Item *, GameAlloc<Item *> > items;
    ~Reader();
    void clear() __asm__("func_0020E640");
    static void operator delete(void *p) { func_005C1628(p); }
};

Reader::~Reader()
{
    clear();
}
