struct Ref { char *p; int pad[3]; };
struct Obj { char *p; int pad[3]; };
struct VE { short delta; short idx; int (*fn)(void *); };
struct Hold { char *vt; int a; int b; };

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mListBox__initHandleFromCast(void *arg0, int arg1) throw();
extern "C" void mRenderContextHandle__initRetained(void *a, void *b);
extern "C" void mRenderContextHandle__destroy(void *a, int b);
extern "C" void mWidgetHandle__initRetained(void *a, void *b);
extern "C" void mWidgetHandle__destroy(void *a, int b);
extern "C" void func_002B4FD8(void *a, int b, int c, int d);

static inline int *st(int *p, int v) { *p = v; return p; }

extern "C" void MListBox__setItemWidget(void *self, int a1, int count, Hold *a3) {
    if (count == 3) {
        Obj o;
        Ref r1;
        Ref r2;
        int t1;
        int t2;
        mListBox__initHandleFromCast(&o, a1);
        Ref *p1 = &r1;
        mRenderContextHandle__initRetained(p1, st(&t1, a3->a));
        int v2 = a3->b;
        int *q2 = &t2;
        Ref *p2 = &r2;
        *q2 = v2;
        mWidgetHandle__initRetained(p2, q2);
        char *obj = a3->vt;
        a3 = (Hold *)o.p;
        VE *ve = (VE *)(*(char **)(obj + 4) + 0x58);
        func_002B4FD8(a3, ve->fn(obj + ve->delta), (int)p1->p, (int)p2->p);
        mWidgetHandle__destroy(p2, 2);
        mRenderContextHandle__destroy(p1, 2);
        mListBoxHandle__destroy(&o, 2);
    }
}
