/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (set(float &, float) reference setter that picks the address registers; state stored before kind for allocation). Rewritten naturally it is 174 of 178 instructions off. Not part of the build. */
/* Race-unit object reset: after func_00378CB8 it records state 0xE and the kind, then two unit
 * scales, then draws two random polar offsets (radius rnd * 6 + 1, angle rnd * 2pi through
 * func_0057D1F0 / func_0057D2B8, height rnd * 4 + 3), clamps the scale to 1 when below 0.01, draws
 * six velocity components and two more values, and resets the flags (two byte fields of the u64
 * at 0x310). 2pi is written 6.2831853f because this compiler truncates the literal to retail's
 * 0x40C90FDA. Storing the state before the kind keeps the kind alive (in $s0) while sched1 issues
 * the &a.x / &a.z addresses, so they take $s1/$s2 and &a.y gets $s0 as in retail. */
typedef unsigned long long u64;
struct Vec3 { float x, y, z; };
struct Obj {
    char p0[0xC]; float fC; char p10[0xE8 - 0x10]; int fE8; int fEC; char pF0[0x148 - 0xF0]; int f148;
    char p14C[0x180 - 0x14C]; void *rng; int f184; char a188[0x10]; char a198[0x10];
    char p1A8[0x2D4 - 0x1A8]; float f2D4; Vec3 a; Vec3 b; Vec3 c; Vec3 d; float f308; int f30C; u64 f310;
};
extern "C" void func_00378CB8(Obj *);
extern "C" void func_00384908(void *, float);
extern "C" float func_00578598(void *);
extern "C" float func_0057D1F0(float);
extern "C" float func_0057D2B8(float);
static inline void set(float &d, float v) { d = v; }
extern "C" void func_003834A0(Obj *self, int kind, float scale) {
    void *rng = self->rng;
    func_00378CB8(self);
    self->f148 = 0xE;
    self->f184 = kind;
    func_00384908(self->a188, 1.0f);
    func_00384908(self->a198, 1.0f);
    float r = func_00578598(rng) * 6.0f + 1.0f;
    float t = func_00578598(rng) * 6.2831853f;
    set(self->a.x, r * func_0057D1F0(t));
    set(self->a.z, r * func_0057D2B8(t));
    set(self->a.y, func_00578598(rng) * 4.0f + 3.0f);
    float r2 = func_00578598(rng) * 6.0f + 1.0f;
    float t2 = func_00578598(rng) * 6.2831853f;
    set(self->b.x, r2 * func_0057D1F0(t2));
    set(self->b.z, r2 * func_0057D2B8(t2));
    set(self->b.y, func_00578598(rng) * 4.0f + 3.0f);
    if (scale < 0.01f) scale = 1.0f;
    self->f308 = scale;
    set(self->c.x, func_00578598(rng) * 1.5f - 0.75f);
    set(self->c.y, func_00578598(rng) * 0.6f + 0.4f);
    set(self->c.z, func_00578598(rng) * 3.0f - 1.5f);
    set(self->d.x, func_00578598(rng) * 1.5f - 0.75f);
    set(self->d.y, func_00578598(rng) * 0.6f + 0.4f);
    set(self->d.z, func_00578598(rng) * 3.0f - 1.5f);
    self->f2D4 = func_00578598(rng) * 40.0f - 20.0f;
    float v = func_00578598(rng) * 30.0f;
    *(int *)&self->f310 = 0;
    self->fEC = 0;
    self->fE8 = 1;
    self->f30C = 0;
    self->f310 &= 0xFFFFFF00FFFFFFFFULL;
    self->f310 = (self->f310 & 0xFFFF00FFFFFFFFFFULL) | 0x10000000000ULL;
    self->fC = v + 40.0f;
}
