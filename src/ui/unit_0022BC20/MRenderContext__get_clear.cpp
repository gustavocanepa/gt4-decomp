struct Target { char pad[0x128]; int flag; };
struct Owner { char pad[0x10]; Target *target; };
struct Slot { short delta; short pad; int (*fn)(void *); };
struct Obj { int pad; Slot *vt; };
extern "C" void mRenderContextHandle__destroy(void *, int) throw();
extern "C" void *mRenderContext__initHandleFromCast(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void MRenderContext__get_clear(void **out, void *arg1, int n, Obj **args) {
    Owner *a[4];
    void *b[4];
    if (n == 0) {
        mRenderContext__initHandleFromCast(a, arg1);
        void **pb = b;
        adhoc__boxInt(pb, a[0]->target->flag != 0);
        if (out != pb) {
            void *value = pb[0];
            if (value) RefCounter__retain(value);
            void *old = out[0];
            if (old) RefCounter__release(old);
            out[0] = value;
        }
        HInt__dtor(pb, 2);
        mRenderContextHandle__destroy(a, 2);
        return;
    }
    if (n > 0) {
        mRenderContext__initHandleFromCast(a, arg1);
        Obj *obj = args[0];
        Target *target = a[0]->target;
        Slot *slot = obj->vt + 11;
        target->flag = slot->fn((char *)obj + slot->delta) != 0;
        mRenderContextHandle__destroy(a, 2);
    }
}
