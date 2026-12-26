/* compiler: ee-gcc2.96-stl */
#include <stl_tree.h>
#include <stl_map.h>
extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_00575DA0(void *) throw();
extern "C" void func_005C1628(void *) throw();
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
    void deallocate(T *p, size_type n) { func_00575DA0(p); }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
struct Sub { ~Sub() throw() asm("func_004CA4D0"); };
typedef pair<const int, void *> Value;
typedef map<int, void *, less<int>, GameAlloc<Value> > Map;
extern "C" void func_004CB040(Sub *);

extern "C" void func_00574DA8(void *, int);
struct Member { char pad[0x5C]; };
struct Obj { int pad0; Sub *sub; Map m; char pad14[4]; Member member; int vptr; };
extern int D_00689568[];
template<> void _Rb_tree<int, Value, _Select1st<Value>, less<int>, GameAlloc<Value> >::_M_erase(_Link_type) asm("func_0060C130");
extern "C" void func_004CB7B0(Obj *self, int flags) {
    self->vptr = (int)D_00689568;
    func_004CB040(self->sub);
    delete self->sub;
    for (Map::const_iterator it = self->m.begin(); it != self->m.end(); ) {
        func_00575DA0((*it).second);
    }
    self->m.clear();
    func_00574DA8(&self->member, 2);
    self->m.~Map();
    if (flags & 1) func_005C1628(self);
}
