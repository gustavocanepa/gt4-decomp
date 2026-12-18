/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Obj { char pad[0x1C]; float f1C; float f20; };
struct H { Obj *o; char pad[0xC]; };
struct W { s32 v; char pad[0xC]; };

extern "C" void mFadeActorHandle__destroy(void *, int) throw();
extern "C" void mFadeActor__initHandleFromCast(void *, void *) throw();
extern "C" void ui__writeWordAt0x14_0020C288(void *, s32);
extern "C" void ui__writeWordPairAt0x34And0x3C(void *, s32);
extern "C" void func_0020C3E0(void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" float adhoc__readFloatAt0x10(s32);

struct Number {
    int v; char pad[12];
    Number(char *p) { hFloat__initHandleFromCast(this, p); }
    ~Number() { HFloat__dtor(this, 2); }
    operator float() { return adhoc__readFloatAt0x10(v); }
};

extern "C" void MFadeActor__script_init(void *arg0, void *arg1, s32 arg2, char *arg3) {
    if (arg2 > 0) {
        H h;
        W v;
        float a = 1.0f;
        float b;
        mFadeActor__initHandleFromCast(&h, arg1);
        W *pv = &v;
        mWidget__initHandleFromCast(pv, arg3);
        if (arg2 >= 2) {
            a = Number(arg3 + 4);
        }
        b = 0.0f;
        if (arg2 >= 3) {
            b = Number(arg3 + 8);
        }
        ui__writeWordAt0x14_0020C288(h.o, pv->v);
        h.o->f1C = a;
        h.o->f20 = b;
        ui__writeWordPairAt0x34And0x3C(h.o, 1);
        func_0020C3E0(h.o);
        ui__writeWordPairAt0x34And0x3C(h.o, 0);
        mWidgetHandle__destroy(pv, 2);
        mFadeActorHandle__destroy(&h, 2);
    }
}
