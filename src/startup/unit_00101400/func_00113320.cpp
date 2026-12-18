#include "types.h"
struct A8 { s32 p0; };
struct B60 { char pad[8]; s32 p8; };
struct Q { char pad[0x60]; s32 p60; char pad2[0x70 - 0x64]; s32 p70; };
struct W { char pad[0x6C]; s32 q; };
struct Frame {
    char car[0x10];
    char o10[0x20];
    s32 f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58;
    char pad5C[4];
    char sp60[0x10];
};
extern char *D_00622F4C;
extern "C" void func_0010F718(void *, void *);
extern "C" void ShowRoomCar__structor_0(void *);
extern "C" void ShowRoomCar__dtor(void *, s32);
extern "C" void func_00364868(void *, void *, s32);
extern "C" s32 func_00364E90(void *, void *, s32, s32);
extern "C" s32 race__readS16At0x1648Via0x0(void *, s32);
extern "C" void *func_00433260(s32, s32, s32, void *);
extern "C" s32 func_00433C10(void *, s32);
extern "C" s32 func_00445350(void *);
extern "C" s32 race__readDoublewordAt0x0(void *);
extern "C" s32 database__readD_006235A8RowByteAt0x3A(void *);
extern "C" s32 database__readRowByteAt0x38(void *);
extern "C" s32 func_004472A0(s32);
extern "C" s32 func_004482C0(s32);
extern "C" s32 func_00448398(s32);
extern "C" s32 race__return17(void);

extern "C" void func_00113320(W *arg0, s32 *arg1) {
    Frame f;
    Q *q = (Q *)arg0->q;
    char *s0 = (char *)((A8 *)((B60 *)q->p60)->p8)->p0 + 0x20;
    s32 s3 = func_00445350(s0);
    s32 s1 = func_004472A0(q->p70);
    ShowRoomCar__structor_0(&f);
    func_00364868(&f, s0, 0);
    f.f30 = race__return17();
    f.f34 = func_004482C0(race__readDoublewordAt0x0(s0));
    f.f38 = func_00448398(s1);
    f.f3C = 0;
    f.f40 = func_00364E90(&f, f.sp60, 0x7073, 0);
    s32 v = race__readS16At0x1648Via0x0(&f, 0x6B67);
    s32 a = *arg1;
    f.f44 = v;
    f.f4C = a;
    f.f48 = 0;
    f.f50 = database__readD_006235A8RowByteAt0x3A(s0);
    f.f54 = database__readRowByteAt0x38(s0);
    f.f58 = s3;
    char *o10b = f.o10;
    func_0010F718(&f.f30, o10b);
    char *o10 = f.o10;
    func_00433260(func_00433C10(D_00622F4C + 0x14A30, s1), *arg1, s3, o10);
    ShowRoomCar__dtor(&f, 2);
}
