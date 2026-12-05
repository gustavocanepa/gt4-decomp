/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0/MMI instruction each (asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_LQC2(n, m) __asm__ volatile("lqc2 $vf" #n ", %0" : : "m"(m))
#define MMI_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "0"(hi), "r"(lo))
#define MMI_PCPYUD(d, s) __asm__("pcpyud %0, %1, %1" : "=r"(d) : "r"(s))
#define VU_QMTC2(v, n) __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(v))
#define VU_QMFC2(v, n) __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(v))
#define VU_MULAX(a, b) __asm__ volatile("vmulax.xyzw ACC, $vf" #a ", $vf" #b "x")
#define VU_MADDAY(a, b) __asm__ volatile("vmadday.xyzw ACC, $vf" #a ", $vf" #b "y")
#define VU_MADDAZ(a, b) __asm__ volatile("vmaddaz.xyzw ACC, $vf" #a ", $vf" #b "z")
#define VU_MADDW(d, a, b) __asm__ volatile("vmaddw.xyzw $vf" #d ", $vf" #a ", $vf" #b "w")
#define USD(m, v) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(v))
#define USW(m, v) __asm__ volatile("usw %1, %0" : "=m"(m) : "r"(v))

struct Vec3 { float x, y, z; };
struct Mat44 { u128 m[4]; };
struct Point4 { u64 xy; u64 zw; } __attribute__((packed));
struct PackedVec3 { u64 xy; int z; } __attribute__((packed));

struct Shape {
    char pad0[2];
    u8 flags;
    s8 count;
    char pad4[0xC];
    Point4 points[7];
};

struct ShapeEntry {
    char pad0[0x20];
    Shape shape;
};

struct Init {
    u8 shape;
    char pad1[7];
    float px, py, pz;
    float rx, ry, rz;
};

struct Obj {
    int pad0;
    float rx, ry, rz;
    union {
        struct { float px, py, pz; } f;
        PackedVec3 v;
    } pos;
    int f1C, f20, f24, f28, f2C, f30;
    float plane[4];
    u8 shape;
    u8 f45;
    s8 f46, f47;
    int f48, f4C, f50, f54;
    u8 f58, f59, f5A;
};

extern ShapeEntry *D_006D6054;
extern Vec3 D_006A3950;

extern "C" void func_003E2268(Mat44 *out, Vec3 *from, Vec3 *to);
extern "C" void func_003E24F0(Mat44 *r, float x, float y, float z);
extern "C" void func_003E2600(float *out, Mat44 *in);
extern "C" void func_003E29C8(Obj *self);
extern "C" u32 func_003E29F8(Obj *self);
extern "C" void func_003E4930(Obj *self, Mat44 *m);
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004A7550(Mat44 *m);
extern "C" void func_004A7698(Mat44 *m);

extern "C" void func_003E2710(Obj *self, Init *init) {
    self->shape = init->shape;
    self->pos.f.px = init->px;
    self->pos.f.py = init->py;
    self->pos.f.pz = init->pz;
    self->rx = init->rx;
    self->ry = init->ry;
    self->rz = init->rz;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f2C = 0;
    self->f30 = 0;
    func_003E29C8(self);
    self->f58 = 2;
    self->f59 = 2;
    self->f5A = 2;
    self->f45 = 0;
    Shape *s = &D_006D6054[self->shape].shape;
    self->pos.f.py += 1.0f;
    self->f48 = -1;
    self->f46 = -0x80;
    self->f47 = -0x80;
    func_003E29F8(self);
    self->pos.f.py -= 1.0f;
    unsigned int fl = s->flags;
    if ((fl >> 1) & 1) goto done;
    {
        Vec3 up = D_006A3950;
        Mat44 m;
        func_003E2268(&m, &up, (Vec3 *)self->plane);
        func_004A53F8();
        func_004A7454();
        func_004A7698(&m);
        func_003E24F0(&m, init->rx, init->ry, init->rz);
        func_004A7698(&m);
        func_004A7550(&m);
        func_004A5400();
        func_003E2600(&self->rx, &m);
        func_003E4930(self, &m);

        float out[3];
        u128 v;
        u64 lo, hi;
        VU_NOP();
        VU_LQC2(20, m.m[0]);
        VU_LQC2(21, m.m[1]);
        VU_LQC2(22, m.m[2]);
        VU_LQC2(23, m.m[3]);
        u64 pxy = ((PackedVec3 *)&self->pos)->xy;
        int pz = ((PackedVec3 *)&self->pos)->z;
        MMI_PCPYLD(v, pz, pxy);
        VU_QMTC2(v, 23);
        MMI_PCPYLD(v, s->points[0].zw, s->points[0].xy);
        VU_QMTC2(v, 1);
        VU_MULAX(20, 1);
        VU_MADDAY(21, 1);
        VU_MADDAZ(22, 1);
        VU_MADDW(1, 23, 1);
        VU_QMFC2(lo, 1);
        MMI_PCPYUD(hi, lo);
        USD(*(u64 *)&out[0], lo);
        USW(*(u32 *)&out[2], hi);
        float x = out[0], y = out[1], z = out[2];
        self->pos.f.py += -(x * self->plane[0] + z * self->plane[2] + self->plane[3]) / self->plane[1] - y;
    }
done:
    self->f4C = 0;
    self->f50 = 0;
    self->f54 = 0;
}
