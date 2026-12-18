/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Q { char pad[0x10]; s32 f10; };
struct H { Q *p; s32 pad[3]; };
extern "C" void mCarGarageHandle__destroy(void *, int);
extern "C" void mCarGarage__initHandleFromCast(void *, void *);
extern "C" int gamedata__readWordAt0x14_00147D80(void *);
extern "C" void func_00148140(void *, s32);
extern "C" void mGameHandle__destroy(void *, int) throw();
extern "C" void mGame__initHandleFromCast(void *) throw();
extern "C" void RefHandle__initRetained_00309348(void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void func_0043DE40(s32, int);
extern "C" void func_0043E240(s32);
extern "C" s32 race__passWordAt0x490AsSecondArg_00441248(s32);
extern "C" s32 race__readDoublewordAt0x0(s32);

extern "C" void MGame__get_car_garage_2p(s32 *out, s32 unused, s32 n, s32 *arg3) {
    H h;
    mGame__initHandleFromCast(&h);
    s32 v = h.p->f10 + 0x3A900;
    mGameHandle__destroy(&h, 2);
    if (n > 0) {
        if (*arg3 == 0) {
            func_0043E240(v);
        } else {
            mCarGarage__initHandleFromCast(&h, arg3);
            func_0043DE40(v, gamedata__readWordAt0x14_00147D80(h.p));
            mCarGarageHandle__destroy(&h, 2);
        }
        return;
    }
    if (race__readDoublewordAt0x0(race__passWordAt0x490AsSecondArg_00441248(v)) != -1) {
        func_00148140(&h, v);
        if (out != (s32 *)&h) {
            s32 nv = (s32)h.p;
            if (nv) RefCounter__retain(nv);
            if (*out) RefCounter__release(*out);
            *out = nv;
        }
        mCarGarageHandle__destroy(&h, 2);
        return;
    }
    s32 zero = 0;
    RefHandle__initRetained_00309348(&h, &zero);
    if (out != (s32 *)&h) {
        s32 nv = (s32)h.p;
        if (nv) RefCounter__retain(nv);
        if (*out) RefCounter__release(*out);
        *out = nv;
    }
    RefHandle__destroy_00309378(&h, 2);
}
