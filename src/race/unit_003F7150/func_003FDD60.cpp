/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Tests whether the point 'pos' lies inside a box around the car (margins 0.04/0.04/0.05 unless 'size' gives them).
 * Returns 0 early when pos is more than 5 units beyond the margin from the car's position. Otherwise it loads the
 * car's matrix (position plus yaw/pitch/roll in degrees), transforms five reference points built from the car's
 * extents (func_003F37xx), turns the six template planes at D_006A41A8 into planes through those points, and asks
 * func_003FDC88 whether pos is inside them. An unused Vec4 declared first and the order of the local arrays reproduce
 * the original's 0x1D0 stack frame; the points are an aggregate initializer so gcc emits the memset plus 1.0 stores. */
static inline float fsqrt(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Obj { char pad[0x18]; void *car; };

extern "C" float func_00344798(void *, float);
extern "C" float func_003447F8(void *, float);
extern "C" float func_00344828(void *, float);
extern "C" float func_00344858(void *, float);
extern "C" float func_00344888(void *, float);
extern "C" float func_003448B8(void *, float);
extern "C" float func_003F3708(void *);
extern "C" float func_003F3720(void *);
extern "C" float func_003F3738(void *);
extern "C" float func_003F3748(void *);
extern "C" void func_005F5268(Vec3 *, Vec3 *);
extern "C" float func_005F5010(Vec3 *);
extern "C" void func_004A0690(void);
extern "C" void func_004A06F0(void);
extern "C" void func_004A53F8(void);
extern "C" int func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004A7844(float, float, float);
extern "C" void func_004A79B0(float);
extern "C" void func_004A7988(float);
extern "C" void func_004A79D8(float);
extern "C" void func_004A7AA8(Vec4 *, Vec4 *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" float func_003FDD30(Vec4 *, Vec4 *);
extern "C" int func_003FDC88(Vec4 *, Vec3 *);
extern "C" Vec4 D_006A41A8[6];

extern "C" int func_003FDD60(Obj *self, Vec3 *pos, float *size)
{
    void *car = self->car;
    float sx = 0.04f, sy = 0.04f, sz = 0x1.999998p-5f;
    float r = 0x1.999998p-5f;
    if (size != 0) {
        sx = size[0];
        sy = size[1];
        sz = size[2];
        r = sx;
        if (sx < sy) r = sy;
        if (r < sz) r = sz;
    }
    Vec4 unused;
    Vec3 v;
    Vec4 planes[6];
    Vec3 *pv = &v;
    float t0 = func_00344798(car, 0.0f);
    float t1 = func_003447F8(car, 0.0f);
    float t2 = func_00344828(car, 0.0f);
    pv->x = t0;
    v.y = t1;
    v.z = t2;
    func_005F5268(pv, pos);
    if (fsqrt(func_005F5010(pv)) - r > 5.0f)
        return 0;

    func_004A0690();
    func_004A53F8();
    float front = func_003F3708(car) + sz;
    float rear = func_003F3720(car) + sz;
    float w = func_003F3738(car) * 0.5f + sx;
    float h = func_003F3748(car) + sy;
    func_004A7454();
    float tx = func_00344798(car, 0.0f);
    float ty = func_003447F8(car, 0.0f);
    float tz = func_00344828(car, 0.0f);
    func_004A7844(tx, ty, tz);
    func_004A79B0(func_003448B8(car, 0.0f) * 0x1.ca5dcp+5f);
    func_004A7988(func_00344858(car, 0.0f) * 0x1.ca5dcp+5f);
    func_004A79D8(-func_00344888(car, 0.0f) * 0x1.ca5dcp+5f);

    Vec4 box[6] = {
        { w, h, -front, 1.0f },
        { -w, h, -front, 1.0f },
        { -w, h, rear, 1.0f },
        { w, h, rear, 1.0f },
        { 0.0f, h, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
    };
    Vec4 out[6];

    int i;
    for (i = 0; i < 6; i++)
        func_004A7AA8(&out[i], &box[i]);

    Vec4 *p;
    for (i = 0, p = planes; i < 6; i++, p++) {
        func_004A7AA8(p, &D_006A41A8[i]);
        p->w = -func_003FDD30(p, &out[i]);
    }
    int ret = func_003FDC88(planes, pos) != 0;
    func_004A5400();
    func_004A06F0();
    return ret;
}
