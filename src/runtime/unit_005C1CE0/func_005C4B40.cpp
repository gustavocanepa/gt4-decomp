typedef int s32;

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(bool);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mRaceCourseMapFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mRaceCourseMapFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" int adhoc__readWordAt0x10_002FE250(void *arg0);

static inline Obj *hget(Handle *h) { return h->p; }

static inline bool chk(Handle *ph, void *a3) {
    hInt__initHandleFromCast(ph, a3);
    return adhoc__readWordAt0x10_002FE250(ph->p) != 0;
}

extern "C" void func_005C4B40(void *arg0, void *arg1, s32 arg2, void *arg3, PM pmf) {
    if (arg2 > 0) {
        Handle o;
        Handle h;
        Handle *po = &o;
        Handle *ph;
        mRaceCourseMapFace__initHandleFromCast(po, arg1);
        ph = &h;
        (hget(po)->*pmf)(chk(ph, arg3));
        HInt__dtor(ph, 2);
        mRaceCourseMapFaceHandle__destroy(po, 2);
    }
}
