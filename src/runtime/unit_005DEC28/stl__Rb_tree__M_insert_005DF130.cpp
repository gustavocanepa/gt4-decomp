/* compiler: ee-gcc2.96-stl */
/* SGI STL (include/stl/stl_tree.h) instantiated by tools/stl.py:
   _Rb_tree<Str, pair<const Str, Val_0028BBF0>, _Select1st, less<Str>, GameAlloc>::_M_insert */
#include <stl_tree.h>

extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);

extern "C" void *func_005DF780(void);

struct Rep {
    int len;
    int cap;
    int ref;
    int sel;
};

struct HeapName {
    const char *name;
};

extern "C" int func_005C2A50(const void *self, const void *other, unsigned int pos, unsigned int n);
extern "C" char *func_005C2560(Rep *rep);
extern "C" HeapName *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, int size, int align, const char *name);

/* the game's reference-counted string (knowledge/runtime-types.md): the pointer is read and
   written as an int so the representation's counters can alias it */
struct Str {
    char *p;
    Str(const Str &o) {
        int q = *(int *)&o.p;
        Rep *r = (Rep *)(q - 0x10);
        int d = q;
        if (r->sel != 0) {
            d = (int)func_005C2560(r);
        } else {
            r->ref = r->ref + 1;
        }
        *(int *)&p = d;
    }
    ~Str() {
        Rep *r = (Rep *)(*(int *)&p - 0x10);
        if (--r->ref == 0) {
            int size = r->cap + 0x10;
            adhoc__deallocateAligned(r, size, 4, typeInfo__Char()->name);
        }
    }
    bool operator<(const Str &o) const { return func_005C2A50(this, &o, 0, (unsigned int)-1) < 0; }
};

extern "C" void RefHandle__copyRetained_0028BBF0(void *self, const void *other);
extern "C" void stl_unknown_dtor(void *self, int in_charge);

struct Val_0028BBF0 {
    int w[1];
    Val_0028BBF0(const Val_0028BBF0 &o) { RefHandle__copyRetained_0028BBF0(this, &o); }
    ~Val_0028BBF0() { stl_unknown_dtor(this, 2); }
};

/* gcc 2.96's type_info: the name first, the vtable pointer after it */
struct TypeInfo {
    const char *name;
};

/* typeid(T).name() of the types this source allocates, without typeid: the game's own __tf getter */
template <class T> struct TypeTag;

/* the game's allocator: every block is tagged with the name of its type */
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

typedef Str Key;
typedef pair<const Str, Val_0028BBF0> Value;
typedef _Rb_tree_node<Value> Node;
template <> struct TypeTag<Node> { static void *tf() { return func_005DF780(); } };

typedef _Rb_tree<Key, Value, _Select1st<Value>, less<Key>, GameAlloc<Value> > Tree;

template Tree::iterator Tree::_M_insert(_Rb_tree_node_base *, _Rb_tree_node_base *, const Value &);
