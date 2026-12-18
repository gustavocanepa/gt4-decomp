typedef int s32;

struct Obj {
    char pad0[4];
};

typedef void *(Obj::*PM)(void);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mInputNumberFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mInputNumberFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline Obj *hget(Handle *h) { return h->p; }

extern "C" void func_005E6D88(void **arg0, void *arg1, s32 arg2, s32 arg3, PM pmf) {
    Handle h;
    Handle o;
    Handle *po = &o;

    mInputNumberFace__initHandleFromCast(po, arg1);
    {
        void *r = (hget(po)->*pmf)();
        Handle *ph = &h;
        adhoc__boxInt(ph, r);
        if ((void *)arg0 != (void *)ph) {
            void *p = ph->p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        HInt__dtor(ph, 2);
    }
    mInputNumberFaceHandle__destroy(po, 2);
}
