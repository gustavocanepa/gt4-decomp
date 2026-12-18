typedef int s32;

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(int);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mEyetoyHandle__destroy(void *arg0, int arg1);
extern "C" void mEyetoy__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" int adhoc__add0x10ToInput_00314920(void *arg0);

static inline Obj *hget(Handle *h) { return h->p; }

static inline int chk(Handle *ph, void *a3) {
    hString__initHandleFromCast(ph, a3);
    return adhoc__add0x10ToInput_00314920(ph->p);
}

extern "C" void func_005CEF88(void *arg0, void *arg1, s32 arg2, void *arg3, PM pmf) {
    if (arg2 > 0) {
        Handle o;
        Handle h;
        Handle *po = &o;
        Handle *ph;
        mEyetoy__initHandleFromCast(po, arg1);
        ph = &h;
        (hget(po)->*pmf)(chk(ph, arg3));
        hStringHandle__destroy(ph, 2);
        mEyetoyHandle__destroy(po, 2);
    }
}
