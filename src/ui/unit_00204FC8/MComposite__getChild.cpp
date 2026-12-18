/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VObj { int data; char *vtbl; };
struct VEntryI { short delta; short index; int (*fn)(void *); };
static inline int vi(VObj *o) {
    VEntryI *e = (VEntryI *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}
extern "C" void mCompositeHandle__destroy(void *, int) throw();
extern "C" void mComposite__initHandleFromCast(void *, void *) throw();
extern "C" int func_00208470(int, int);
extern "C" void mWidgetHandle__initRetained(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MComposite__getChild(int *arg0, void *arg1, int arg2, VObj **arg3) {
    int buf0[4];
    int buf1[4];
    int temp;
    if (arg2 > 0) {
        mComposite__initHandleFromCast(buf0, arg1);
        int self = buf0[0];
        int *ptemp = &temp;
        temp = func_00208470(self, vi(arg3[0]));
        int *p1 = buf1;
        mWidgetHandle__initRetained(p1, ptemp);
        if (arg0 != p1) {
            int newVal = *p1;
            if (newVal != 0) RefCounter__retain(newVal);
            int oldVal = *arg0;
            if (oldVal != 0) RefCounter__release(oldVal);
            *arg0 = newVal;
        }
        mWidgetHandle__destroy(p1, 2);
        mCompositeHandle__destroy(buf0, 2);
    }
}
