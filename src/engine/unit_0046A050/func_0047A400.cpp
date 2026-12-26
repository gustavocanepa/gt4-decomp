/* compiler: ee-gcc2.96-stl */
/* Calls a script function (strobe::ActionInstance::doAction runs its bytecode): the function's local variables are a
 * map<Str2, Val> (SGI STL, include/stl) in a Frame filled with the arguments by func_0047A2A8. When the caller's
 * constant pool was decoded from the function's own pool data it is reused, otherwise a temporary Pool
 * (vector<const u8 *>, decoded by func_00485368) is built. Returns the script value by value. The allocator's
 * zero-size check keeps map()'s _Compare() temporary in memory (knowledge/gt4.md). */
#include <stl_tree.h>
#include <stl_map.h>
#include <stl_vector.h>

extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void free(void *p);

struct Rep {
    int len;
    int cap;
    int ref;
    int sel;
};

extern "C" int func_00608D98(const void *self, const void *other, unsigned int pos, unsigned int n);
extern "C" char *strobe__toUpper(Rep *rep);

/* the game's string: libstdc++ v2 basic_string (knowledge/runtime-types.md) */
struct Str2 {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    static char *grab(Rep *r) {
        if (r->sel)
            return strobe__toUpper(r);
        ++r->ref;
        return (char *)(r + 1);
    }
    Str2(const Str2 &o) : p(grab(o.rep())) {}
    ~Str2() {
        Rep *r = rep();
        if (--r->ref == 0)
            free(r);
    }
    bool operator<(const Str2 &o) const { return func_00608D98(this, &o, 0, (unsigned int)-1) < 0; }
};

extern "C" void func_00476768(void *self, const void *other);

extern "C" void func_004768C0(void *self);

/* the script value (named after its copy constructor, as in the map's other members) */
struct Val_00476768 {
    int type;
    int v;
    Val_00476768() : type(1) {}
    Val_00476768(const Val_00476768 &o) { func_00476768(this, &o); }
    ~Val_00476768() { func_004768C0(this); }
};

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
        return n != 0 ? (T *)func_00575E60(0x10, n * sizeof(T)) : 0;
    }
    void deallocate(T *p, size_type n) {
        free(p);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};

typedef Str2 Key;
typedef Val_00476768 Val;
typedef pair<const Str2, Val> Value;
typedef _Rb_tree<Key, Value, _Select1st<Value>, less<Key>, GameAlloc<Value> > Tree;

template <> void Tree::_M_erase(_Link_type) __asm__("func_00606258");

/* a function's local variables: map<Str2, Val> and the scope it was defined in */
struct Frame {
    map<Key, Val, less<Key>, GameAlloc<Value> > vars;
    int parent;
    Frame(int p) : parent(p) {}
};

typedef unsigned char u8;
typedef unsigned short u16;

/* the constant pool of a script: pointers to its strings, decoded from the data by load() */
struct Pool {
    vector<const u8 *, GameAlloc<const u8 *> > v;
    const u8 *src;
    Pool() : src(0) {}
};
extern "C" void func_00485368(Pool *pool, const u8 *data);

struct Action;
struct Function {
    int pad0;
    const u8 *pc;
    u16 len;
    u16 nargs;
    const u8 *args;
    int parent;
    int pad14[2];
    const u8 *pool;
};
extern "C" Val strobe__ActionInstance__doAction(Action *self, const u8 *pc, int len, Pool *pool, Frame *frame, char *anim);
extern "C" void func_0047A2A8(Function *fn, Frame *frame, void *stack, int nargs);

extern "C" Val func_0047A400(Function *fn, Action *self, int nargs, Pool *pool, char *anim) {
    Frame frame(fn->parent);
    func_0047A2A8(fn, &frame, *(void **)(anim + 0x164), nargs);
    if (pool->src == fn->pool)
        return strobe__ActionInstance__doAction(self, fn->pc, fn->len, pool, &frame, anim);
    Pool own;
    func_00485368(&own, fn->pool);
    return strobe__ActionInstance__doAction(self, fn->pc, fn->len, &own, &frame, anim);
}
