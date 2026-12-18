/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>
#include <stl_function.h>
#include <stl_tempbuf.h>
#include <stl_heap.h>
#include <stl_algo.h>
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
struct Ref {
    void *value;
    Ref(const Ref &) __asm__("func_00309360");
    ~Ref() __asm__("func_00309378");
    Ref &operator=(const Ref &other) {
        if (this != &other) {
            void *p = other.value;
            if (p) RefCounter__retain(p);
            if (value) RefCounter__release(value);
            value = p;
        }
        return *this;
    }
};
struct GarageRef : Ref {
    GarageRef() __asm__("func_00148030");
    GarageRef(const Ref &) __asm__("func_0013BDC0");
    GarageRef(const GarageRef &) __asm__("func_0013BD50");
    ~GarageRef() __asm__("func_0013BD68");
    operator void *() const { return value; }
    GarageRef &operator=(const GarageRef &other) { Ref::operator=(other); return *this; }
};
struct Heap { const char *name; };
extern "C" Heap *func_005C9B50();
extern "C" void *adhoc__allocateAligned(unsigned int, int, const char *);
extern "C" void adhoc__deallocateAligned(void *, unsigned int, int, const char *);
extern "C" unsigned int hArray__size(void *);

template<class T> struct Alloc {
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template<class U> struct rebind { typedef Alloc<U> other; };
    Alloc() {}
    Alloc(const Alloc &) {}
    ~Alloc() {}
    template<class U> Alloc(const Alloc<U> &) {}
    T *allocate(size_type count, const void * = 0) {
        return (T *)adhoc__allocateAligned(count * sizeof(T), 4, func_005C9B50()->name);
    }
    void deallocate(T *p, size_type count) {
        if (p) adhoc__deallocateAligned(p, count * sizeof(T), 4, func_005C9B50()->name);
    }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(T *p, const T &value) { new(p) T(value); }
    void destroy(T *p) { p->~T(); }
};
extern "C" Heap *typeInfo__UnsignedShort();
template<> inline short *Alloc<short>::allocate(size_t count, const void *) {
    return (short *)adhoc__allocateAligned(count * sizeof(short), 4, typeInfo__UnsignedShort()->name);
}
template<> inline void Alloc<short>::deallocate(short *p, size_t count) {
    if (p) adhoc__deallocateAligned(p, count * sizeof(short), 4, typeInfo__UnsignedShort()->name);
}
typedef vector<short, Alloc<short> > WordVec;
extern "C" WordVec *stl__vector__assign_op_005C5790(WordVec *, const WordVec *);
struct Score : WordVec {
    void set_name(const char *) __asm__("func_00146CE8");
    void normalize() __asm__("func_00146BD0");
    Score &operator=(const Score &other) { if (this != &other) stl__vector__assign_op_005C5790(this, &other); return *this; }
};
extern "C" void *gamedata__readWordAt0x14_00147D80(void *);
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *);
extern "C" const char *func_00445450(void *);
struct Elem;
struct Mid {
    Ref ref;
    Score score;
    Mid(const Ref &object, const Score &number) : ref(object), score(number) {}
    operator Elem() const;
};
struct Elem {
    GarageRef ref;
    Score score;
    Elem() : ref(), score() {}
    Elem(const Mid &other) : ref(other.ref), score(other.score) {}
    Elem(const Elem &other) : ref(other.ref), score(other.score) {}
    Elem &operator=(const Elem &other) {
        ref = other.ref;
        score = other.score;
        return *this;
    }
};
inline Mid::operator Elem() const { return Elem(*this); }
struct ArrayRef : Ref {
    ArrayRef(const ArrayRef &) __asm__("func_002ED5A8");
    ~ArrayRef() __asm__("func_002ED5C0");
    Ref &operator[](int) __asm__("HArray__operator_index");
};
inline bool operator<(const Elem &left, const Elem &right) { return left.score < right.score; }
typedef less<Elem> Less;
template<> Elem *__uninitialized_fill_n_aux<Elem *, size_t, Elem>(Elem *, size_t, const Elem &, __false_type) __asm__("func_005C5690");
template<> Elem *__uninitialized_copy_aux<const Elem *, Elem *>(const Elem *, const Elem *, Elem *, __false_type) __asm__("func_005C5C18");
template<> void __introsort_loop<Elem *, Elem, ptrdiff_t, Less>(Elem *, Elem *, Elem *, ptrdiff_t, Less) __asm__("func_005C5908");
template<> void __final_insertion_sort<Elem *, Less>(Elem *, Elem *, Less) __asm__("func_005C5B88");
typedef vector<Elem, Alloc<Elem> > Vec;
extern "C" void func_005C54F0(ArrayRef, Vec, int);
static inline Mid make_score(const Ref &object, const Score &score) {
    return Mid(object, score);
}
extern "C" void func_00146F38(ArrayRef array, int descending) {
    Vec values(hArray__size(array.value));
    for (unsigned int i = 0; i < values.size(); ++i) {
        Score score;
        {
            GarageRef car(array[i]);
            score.set_name(func_00445450(race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(car))));
        }
        score.normalize();
        values[i] = make_score(array[i], score);
    }
    sort(values.begin(), values.end(), Less());
    func_005C54F0(array, values, descending);
}
