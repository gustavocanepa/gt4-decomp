/* NOT MATCHING: 11 of 35 instructions differ. Not part of the build. */
/* D107 (history hunt, work/D1/b18_h1.cpp): the constructor body written out in C (base ctor call, then
 * m10, a, b, the vtable pointer and mC as plain stores) is 11 of 35 under the default profile, better than
 * the C++ constructor form (14, D99). Left: the vtable lui is scheduled early and the m10 store comes before
 * a/b; retail computes a/b, stores them, then m10, the vptr and mC. Guided orders: abmvc 15, mabcv 12,
 * mvabc 12, vabcm 14. */
struct A { char x[168]; };
struct B { char x[108]; };
extern A D_0064C728[];
extern B D_006551B8[];
extern void *D_00689C38;
struct Obj { void *vt; A *a; B *b; int mC; int m10; };
extern "C" void func_0055F4B0(void *arg0);

extern "C" void func_00564B18(Obj *o, int idx)
{
    func_0055F4B0(o);
    o->m10 = 0;
    o->a = &D_0064C728[idx];
    o->b = &D_006551B8[idx];
    o->vt = &D_00689C38;
    o->mC = 0;
}
