/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void mDnasHandle__destroy(void *, int) throw();
extern "C" void mDnas__initHandleFromCast(void *, void *) throw();
extern "C" int func_0028CF70(void *, void *, void *, void *, int);
extern "C" void hArrayHandle__copyRetained(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *hArray__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, int);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void *adhoc__add0x10ToInput_00314920(void *);
extern "C" void *func_00314AD8(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
struct H { void *p; char pad[12]; };
static inline void assign(H *dst, H *src) {
    if (dst != src) {
        void *newVal = src->p;
        if (newVal) RefCounter__retain(newVal);
        void *oldVal = dst->p;
        if (oldVal) RefCounter__release(oldVal);
        dst->p = newVal;
    }
}
extern "C" void MDnas__Initialize(H *out, void *target, int count, H *args) {
    H h0, h10, h20, h30, h40, h50, h60, h70, h80, h90, hA0, hB0;
    hString__initHandleFromCast(&h0, args);
    H *list = &h10;
    hArray__initHandleFromCast(list, (char *)args + 4);
    if (count >= 2) {
        if (count == 2) {
            H *l = &h30;
            hArrayHandle__copyRetained(l, list);
            H *t = &h40;
            mDnas__initHandleFromCast(t, target);
            void *obj = t->p;
            int r = func_0028CF70(obj, adhoc__add0x10ToInput_00314920(h0.p), l, 0, 0x50);
            H *ret = &h20;
            adhoc__boxInt(ret, r != 0);
            assign(out, ret);
            HInt__dtor(ret, 2);
            mDnasHandle__destroy(t, 2);
        } else if (count == 3) {
            H *s = &h20;
            hString__initHandleFromCast(s, (char *)args + 8);
            H *l = &h60;
            hArrayHandle__copyRetained(l, list);
            H *t = &h70;
            mDnas__initHandleFromCast(t, target);
            void *obj = t->p;
            void *text = adhoc__add0x10ToInput_00314920(h0.p);
            int r = func_0028CF70(obj, text, l, func_00314AD8(s->p), 0x50);
            H *ret = &h50;
            adhoc__boxInt(ret, r != 0);
            assign(out, ret);
            HInt__dtor(ret, 2);
            mDnasHandle__destroy(t, 2);
            hStringHandle__destroy(s, 2);
        } else if (count == 4) {
            H *s = &h20;
            hString__initHandleFromCast(s, (char *)args + 8);
            H *num = &h80;
            hInt__initHandleFromCast(num, (char *)args + 12);
            H *l = &hA0;
            hArrayHandle__copyRetained(l, list);
            H *t = &hB0;
            mDnas__initHandleFromCast(t, target);
            void *obj = t->p;
            void *text = adhoc__add0x10ToInput_00314920(h0.p);
            void *extra = func_00314AD8(s->p);
            int r = func_0028CF70(obj, text, l, extra, adhoc__readWordAt0x10_002FE250(num->p));
            H *ret = &h90;
            adhoc__boxInt(ret, r != 0);
            assign(out, ret);
            HInt__dtor(ret, 2);
            mDnasHandle__destroy(t, 2);
            HInt__dtor(num, 2);
            hStringHandle__destroy(s, 2);
        }
    }
    hArrayHandle__destroy(list, 2);
    hStringHandle__destroy(&h0, 2);
}
