/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct TNode { s32 color; TNode *parent; TNode *left; TNode *right; };

struct Map {
    s32 pad0;
    TNode *header;
    s32 size;
    s32 pad_c;
};

struct Obj {
    s32 pad0;
    char *vt;
    char pad8[8];
    Map m1;
    Map m2;
    char *str;
};

extern char mDomNode__vtable[];
extern char D_006974B0[];
extern "C" S00659988 *typeInfo__Char(Obj *self) throw();
extern "C" void func_005D7C40(void *, TNode *) throw();
extern "C" void func_005D7D10(void *, TNode *) throw();
extern "C" S00659988 *func_005D8210(void);
extern "C" S00659988 *func_005D8260(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void hObject__dtor(void *, s32);

extern "C" void mDomNode__dtor(Obj *self, s32 flags) {
    Map *m1 = &self->m1;
    self->vt = mDomNode__vtable;
    {
        Rep *q = (Rep *)(self->str) - 1;
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char(self)->name);
        }
    }
    Map *m2 = &self->m2;
    if (m2->size != 0) {
        func_005D7D10(m2, m2->header->parent);
        m2->header->left = m2->header;
        m2->header->parent = 0;
        m2->header->right = m2->header;
        m2->size = 0;
    }
    TNode *h2 = m2->header;
    adhoc__deallocateAligned(h2, 0x18, 4, func_005D8260()->name);
    if (m1->size != 0) {
        func_005D7C40(m1, m1->header->parent);
        m1->header->left = m1->header;
        m1->header->parent = 0;
        m1->header->right = m1->header;
        m1->size = 0;
    }
    TNode *h1 = m1->header;
    adhoc__deallocateAligned(h1, 0x18, 4, func_005D8210()->name);
    hObject__dtor(self, 0);
    if (flags & 1)
        return adhoc__deallocateAligned(self, 0x34, 4, D_006974B0);
}
