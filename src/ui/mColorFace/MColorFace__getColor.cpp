/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Handle { void *p; char pad[12]; };
extern "C" void mColorFace__initHandleFromCast(void *, void *) throw();
extern "C" void mColorFaceHandle__destroy(void *, int) throw();
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int func_002861D8(void *, int);
extern "C" void mColorObject__allocateHandle_00204558(void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void mColorObjectHandle__destroy(void *, int);
static inline void *get(Handle *h) { return h->p; }
static inline void assign(Handle *out, const Handle *src) {
    if (out != src) {
        void *p = src->p;
        if (p) RefCounter__retain(p);
        if (out->p) RefCounter__release(out->p);
        out->p = p;
    }
}
extern "C" void MColorFace__getColor(Handle *out, void *src, int n, void *arg) {
    Handle copy;
    Handle temp;
    mColorFace__initHandleFromCast(&copy, src);
    int index = -1;
    if (n > 0) {
        hInt__initHandleFromCast(&temp, arg);
        index = adhoc__readWordAt0x10_002FE250(get(&temp));
        HInt__dtor(&temp, 2);
    }
    mColorObject__allocateHandle_00204558(&temp, func_002861D8(copy.p, index));
    assign(out, &temp);
    mColorObjectHandle__destroy(&temp, 2);
    mColorFaceHandle__destroy(&copy, 2);
}
