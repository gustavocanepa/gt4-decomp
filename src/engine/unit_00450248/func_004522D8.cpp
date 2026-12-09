/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
typedef unsigned long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef u64 u64_a4 __attribute__((aligned(4)));

/* A 12-byte (x, y, z) point with no alignment: x and y read as one doubleword. */
struct Vec3In { u64 xy; u32 z; } __attribute__((packed));
/* Four integers read back from a VU0 register. */
union VuOut { struct { u64_a4 xy; u32 z; } s; float f[4]; };

/* One VU0/MMI instruction each (config/asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "r"(hi), "r"(lo))
#define VU_QMTC2_VF1(v) __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(v))
#define VU_MULAX_24_1() __asm__ volatile("vmulax.xyzw ACC, $vf24, $vf1x")
#define VU_MADDAY_25_1() __asm__ volatile("vmadday.xyzw ACC, $vf25, $vf1y")
#define VU_MADDAZ_26_1() __asm__ volatile("vmaddaz.xyzw ACC, $vf26, $vf1z")
#define VU_MADDW_1_27() __asm__ volatile("vmaddw.xyzw $vf1, $vf27, $vf0w")
#define VU_DIV_Q_1W() __asm__ volatile("vdiv Q, $vf0w, $vf1w")
#define VU_MINI_1_22() __asm__ volatile("vmini.xyzw $vf1, $vf1, $vf22")
#define VU_WAITQ() __asm__ volatile("vwaitq")
#define VU_MULQ_1() __asm__ volatile("vmulq.xyzw $vf1, $vf1, Q")
#define VU_QMFC2_VF1(d) __asm__ volatile("qmfc2.ni %0, $vf1" : "=r"(d))
#define VU_PCPYUD(d, s) __asm__("pcpyud %0, %1, %1" : "=r"(d) : "r"(s))
#define VU_USD(m, r) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(r))
#define VU_USW(m, r) __asm__ volatile("usw %1, %0" : "=m"(m) : "r"(r))

struct Track { float pad[12]; float x, y; };
struct Owner { char pad[0x94]; Track tracks[1]; };

static inline float sqrt_s(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" void func_0049E3E0(void);
extern "C" float func_0057D488(float x);

extern "C" float func_004522D8(Owner *self, Vec3In *in, int index) {
    /* Volatile: retail reads v.y again after the t->x store. */
    volatile union VuOut v;
    float x;
    u128 q;
    u64 lo;
    u64 xy;
    u32 hi;
    /* One variable for both address steps (element base, then the tracks offset): as two
       pseudos the base takes $v0 and the offset add is no longer done in place. */
    Track *t = (Track *)((char *)self + index * sizeof(Track));
    float dx, dy;

    t = (Track *)((char *)t + 0x94);
    func_0049E3E0();
    VU_NOP();
    /* Contrived: the same read in both arms. The compiler merges the arms and drops the test
       after register allocation, so no code is added, but until then `in` has two more
       references and spans blocks, which ranks it above the track pointer ($s0 / $s1 as in
       the original). Written once, the two registers come out swapped. */
    if (in != 0) xy = in->xy; else xy = in->xy;
    VU_PCPYLD(q, in->z, xy);
    VU_QMTC2_VF1(q);
    VU_MULAX_24_1();
    VU_MADDAY_25_1();
    VU_MADDAZ_26_1();
    VU_MADDW_1_27();
    VU_DIV_Q_1W();
    VU_MINI_1_22();
    VU_WAITQ();
    VU_MULQ_1();
    do {
        VU_QMFC2_VF1(lo);
        VU_PCPYUD(hi, lo);
        VU_USD(v.s.xy, lo);
        VU_USW(v.s.z, hi);
    } while (0);
    x = v.f[0];
    dx = x - t->x;
    dy = v.f[1] - t->y;
    t->x = x;
    t->y = v.f[1];
    return func_0057D488(sqrt_s(dx * dx + dy * dy) * -20.0f);
}
