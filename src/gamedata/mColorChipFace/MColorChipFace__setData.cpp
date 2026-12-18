/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct VT { s16 off; s16 pad; s32 (*fn)(void *); };
struct Obj { char pad[4]; char *vt; };
struct Holder { char pad[4]; Obj *o; };

extern "C" void mCarGarageHandle__destroy(void *, int);
extern "C" void mCarGarage__initHandleFromCast(void *, void *);
extern "C" void mColorChipFaceHandle__destroy(void *, int) throw();
extern "C" void mColorChipFace__initHandleFromCast(void *, void *) throw();
extern "C" void func_00158B78(void *, void *, int);

extern "C" void MColorChipFace__setData(void *arg0, void *arg1, int arg2, Holder *arg3) {
    void *sp[8];
    void *sp20[8];
    void *sp40[4];
    if (arg2 >= 2) {
        Obj *o = arg3->o;
        VT *v = (VT *)(o->vt + 0x58);
        s32 r = v->fn((char *)o + v->off);
        mColorChipFace__initHandleFromCast(sp, arg1);
        void *h = sp[0];
        void **p = sp20;
        mCarGarage__initHandleFromCast(p, arg3);
        func_00158B78(h, *p, r);
        mCarGarageHandle__destroy(p, 2);
        mColorChipFaceHandle__destroy(sp, 2);
    } else if (arg2 > 0) {
        mColorChipFace__initHandleFromCast(sp, arg1);
        void *h = sp[0];
        void **p = sp40;
        mCarGarage__initHandleFromCast(p, arg3);
        func_00158B78(h, *p, -1);
        mCarGarageHandle__destroy(p, 2);
        mColorChipFaceHandle__destroy(sp, 2);
    }
}
