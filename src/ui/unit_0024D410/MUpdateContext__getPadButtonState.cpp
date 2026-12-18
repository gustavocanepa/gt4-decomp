/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct RefCounter;
struct E { short delta, index; void *(*fn)(void *); };
struct E2 { short delta, index; void *(*fn)(void *, void *); };
struct O { int pad; char *vt; };
extern "C" void mUpdateContext__initHandleFromCast(void *, void *) throw();
extern "C" void mUpdateContextHandle__destroy(void *, int) throw();
extern "C" void adhoc__boxInt(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);
extern "C" void MUpdateContext__getPadButtonState(s32 *out, void *in, int n, O **other) {
    s32 b0[4];
    s32 b1[4];
    if (n == 1) {
        mUpdateContext__initHandleFromCast(b0, in);
        O *o = *other;
        char *self = (char *)b0[0];
        E *e = (E *)(o->vt + 0x58);
        E2 *e2 = (E2 *)(((O *)self)->vt + 0x1d8);
        self = self + e2->delta;
        void *r = e->fn((char *)o + e->delta);
        r = e2->fn(self, r);
        s32 *p = b1;
        adhoc__boxInt(p, r);
        if (out != p) {
            s32 v = *p;
            if (v) RefCounter__retain((RefCounter *)v);
            s32 old = *out;
            if (old) RefCounter__release((RefCounter *)old);
            *out = v;
        }
        HInt__dtor(p, 2);
        mUpdateContextHandle__destroy(b0, 2);
    }
}
