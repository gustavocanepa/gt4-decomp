#include "types.h"

struct Item {
    s32 x;
    ~Item() __asm__("func_002B5E70");
};

struct Heap { const char *name; };
extern "C" Heap *typeInfo__Char(void);
extern "C" Heap *MListItem__tf(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mScrollable__dtor(void *, s32);
extern char mListBox__vtable[];

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };

template<class I> inline Item *value_type(const I &) { return 0; }

static inline void destroy_range(Item *first, Item *last) {
    Item *t = first;
    value_type(t);
    for (; first != last; ++first)
        first->~Item();
}

struct Vec {
    s32 pad0;
    Item *begin;
    Item *end;
    Item *cap;
    void destroy() {
        Item *b = begin;
        Item *e = end;
        Item *t = b;
        value_type(t);
        Item *p = b;
        for (; p != e; ++p)
            p->~Item();
        Item *b2 = begin;
        s32 n = cap - b2;
        if (b2)
            adhoc__deallocateAligned(b2, n * 4, 4, MListItem__tf()->name);
    }
};

struct Obj {
    s32 pad0;
    char *vt;
    char pad8[0xC0];
    Vec arr[2];
    char pad_e8[0x6C];
    char *str;
};

extern "C" void mListBox__dtor(Obj *self, s32 flags) {
    self->vt = mListBox__vtable;
    {
        Rep *q = (Rep *)(self->str) - 1;
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    hFunctionObjectHandle__destroy((char *)self + 0x118, 2);
    hFunctionObjectHandle__destroy((char *)self + 0x114, 2);
    hFunctionObjectHandle__destroy((char *)self + 0x110, 2);
    if (self->arr) {
        Vec *e = self->arr + 2;
        Vec *a = self->arr;
        while (a != e) {
            --e;
            e->destroy();
        }
    }
    mScrollable__dtor(self, 0);
    if (flags & 1)
        adhoc__deallocateAligned(self, 0x158, 4, "RefCounter");
}
