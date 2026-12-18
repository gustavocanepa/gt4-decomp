/* compiler: ee-gcc2.96-stl */
/* SGI STL partial_sort: handle and string key.
   Reproduce with knowledge/recipes/scored_sort.py; public headers: THIRD_PARTY.md. */
#define __introsort_loop func_005C6DA8
#define __unguarded_partition func_005C7E68
#define __partial_sort func_005C7F98
#define __insertion_sort func_005C80F0
#define sort_heap func_005C8F18
#define __make_heap func_005C9050
#define __adjust_heap func_005C90F8
#define __push_heap func_005C9698
#define __unguarded_linear_insert func_005C9288
#define __unguarded_insertion_sort_aux func_005C8288
#include <stl_algobase.h>
#include <stl_iterator.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <limits.h>
#include <stdlib.h>
#include <stl_tempbuf.h>
#include <stl_algo.h>

/* Existing game helpers: copy/destroy a handle, then retain/release an object. */
extern "C" void *mCarGarageHandle__copyRetained(void *, const void *);
extern "C" void mCarGarageHandle__destroy(void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

struct RefCountedHandle_005C7F98 {
    void *object;
    RefCountedHandle_005C7F98(const RefCountedHandle_005C7F98 &other) {
        mCarGarageHandle__copyRetained(this, &other);
    }
    ~RefCountedHandle_005C7F98() { mCarGarageHandle__destroy(this, 2); }
    RefCountedHandle_005C7F98 &operator=(const RefCountedHandle_005C7F98 &other) {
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

extern "C" int func_0057F238(const char *, const char *);

struct StringSortEntry_005C7F98 {
    RefCountedHandle_005C7F98 handle;
    const char *key;
};
struct StringKeyLess_005C7F98 {
    /* The original ABI forwards this byte; an empty comparator differs. */
    char state;
    bool operator()(const StringSortEntry_005C7F98 &a,
                    const StringSortEntry_005C7F98 &b) const {
        return func_0057F238(a.key, b.key) < 0;
    }
};
template void func_005C7F98(StringSortEntry_005C7F98 *, StringSortEntry_005C7F98 *, StringSortEntry_005C7F98 *, StringSortEntry_005C7F98 *, StringKeyLess_005C7F98);
