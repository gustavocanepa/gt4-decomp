#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
};

struct Val {
    Str first;
    char second[4];
};

struct Node {
    s32 color;
    Node *parent;
    Node *left;
    Node *right;
    Val v;
};

extern "C" void mDomNodeListHandle__destroy(void *arg0, int arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" struct S00659988 *func_005D8210(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 cap = q->cap + 0x10;
        adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
    }
}

static inline void destroy(Val *v) {
    mDomNodeListHandle__destroy(v->second, 2);
    str_release(&v->first);
}

extern "C" void func_005D7C40(void *self, Node *x) {
    while (x != 0) {
        Node *y;
        func_005D7C40(self, x->right);
        y = x->left;
        destroy(&x->v);
        adhoc__deallocateAligned(x, 0x18, 4, func_005D8210()->name);
        x = y;
    }
}
