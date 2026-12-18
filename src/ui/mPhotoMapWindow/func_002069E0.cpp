/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * Implementation and interface bindings for mPhotoMapWindow.
 * Handles component initialization, virtual method dispatch, and subsystem updates.
 */
typedef int s32;
typedef short s16;
typedef unsigned int u32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; };
struct Node;
struct VE { s16 delta; s16 pad; void (*fn)(void *, void *); };
struct Node {
    char pad0[4];
    char *vtbl;
    char pad8[0x54 - 8];
    Node *parent;
    Node *prev;
    Node *next;
};
struct List {
    char pad0[0xA0];
    s32 count;
    Node *first;
    Node *last;
};

extern Rep D_00659FA8;
extern char D_0082AA00[];

extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void *adhoc__add0x10ToInput_00305548(void *);
extern "C" s32 func_00306130(void *, void *);
extern "C" void libstream__pass1AsArg1_005769F0(s32);
extern "C" void libstream__pass1AsArg1_00576A28(s32);
extern "C" const char *hModule__getName(void *);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" Str *func_005C2630(Str *, u32, u32, const char *, u32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void func_002069E0(List *self, Node *node, Node *old) {
    Str str;
    RefCounter__retain(node);
    libstream__pass1AsArg1_005769F0((s32)D_0082AA00);
    Node *p = old->prev;
    Node *nx = old->next;
    if (p != 0)
        p->next = node;
    else
        self->first = node;
    if (nx != 0)
        nx->prev = node;
    else
        self->last = node;
    node->prev = old->prev;
    node->next = old->next;
    node->parent = (Node *)self;
    old->prev = 0;
    old->next = 0;
    old->parent = 0;
    libstream__pass1AsArg1_00576A28((s32)D_0082AA00);
    Str *ps = &str;
    const char *name = hModule__getName(node);
    char *d;
    Rep *r = &D_00659FA8;
    if (r->sel != 0) {
        d = func_005C2560(r);
    } else {
        d = (char *)(r + 1);
        r->ref++;
    }
    ps->p = d;
    func_005C2630(ps, 0, -1, name, func_0057F260(name));
    VE *e = (VE *)(node->vtbl + 0x190);
    e->fn((char *)node + e->delta, &str);
    Rep *q = (Rep *)(str.p - 0x10);
    if (--q->ref == 0) {
        s32 cap = q->cap + 0x10;
        adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
    }
    func_00306130(self, adhoc__add0x10ToInput_00305548(old));
    RefCounter__release(old);
}
