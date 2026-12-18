/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VObj { int data; char *vtbl; };
struct VEntryV { short delta; short index; void (*fn)(void *, int, int); };
extern "C" void mCompositeHandle__destroy(void *, int) throw();
extern "C" void mComposite__initHandleFromCast(void *, void *) throw();
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void MComposite__appendChild(void *arg0, void *arg1, int arg2, void *arg3) {
    VObj *buf[4];
    int c[4];
    int a[4];
    int b[4];
    int small = arg2 < 2;
    if (arg2 == 1) {
        mComposite__initHandleFromCast(buf, arg1);
        int *pc = c;
        mWidget__initHandleFromCast(pc, arg3);
        VObj *o = buf[0];
        VEntryV *e = (VEntryV *)(o->vtbl + 0x320);
        e->fn((char *)o + e->delta, 0, *pc);
        mWidgetHandle__destroy(pc, 2);
        mCompositeHandle__destroy(buf, 2);
    } else if (!small) {
        mComposite__initHandleFromCast(buf, arg1);
        int *pa = a;
        mRenderContext__initHandleFromCast(pa, arg3);
        int *pb = b;
        mWidget__initHandleFromCast(pb, (char *)arg3 + 4);
        VObj *o = buf[0];
        VEntryV *e = (VEntryV *)(o->vtbl + 0x320);
        e->fn((char *)o + e->delta, *pa, *pb);
        mWidgetHandle__destroy(pb, 2);
        mRenderContextHandle__destroy(pa, 2);
        mCompositeHandle__destroy(buf, 2);
    }
}
