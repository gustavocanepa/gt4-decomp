/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 3 of 35 instructions differ. Not part of the build. */
/* RaceCourse constructor, NOT MATCHING yet (3 of 35: after the second member
   constructor retail issues the listener's owner store before the vtable
   lui and the -1 load; ours issues lui and li first). Kept as the closest
   real-C++ form: see the attempts diary. */
struct PitmenData__structor_0 { char d[0x70]; PitmenData__structor_0(); };
struct func_004072E0 { int a, b; func_004072E0(); };
struct RaceCourse;
struct B0 { virtual void key(); };
struct D_0067E1F0 : B0 {
    RaceCourse *owner;
    int f8, fC, f10, f14, f18, f1C, f20;
    D_0067E1F0(RaceCourse *o) : owner(o) {}
    virtual void key();
};
struct RaceCourse {
    int m0, m4, m8, mC, m10, m14, m18;
    PitmenData__structor_0 pit;
    func_004072E0 file;
    D_0067E1F0 sub;
    RaceCourse();
    virtual void key();
};
RaceCourse::RaceCourse() : m0(0), m4(0), m8(0), mC(0), m10(0), m14(0), m18(0), sub(this) {
    sub.f18 = 0;
    sub.f20 = 0;
    sub.f8 = 0;
    sub.fC = 0;
    sub.f10 = 0;
    sub.f14 = 0;
    sub.f1C = -1;
}
