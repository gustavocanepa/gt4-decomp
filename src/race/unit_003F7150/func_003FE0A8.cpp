/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Box/frustum test sibling of func_003FDD60: builds a box around the car (dimensions from func_003F37xx plus fixed
 * margins 0.1/0.15/0.08 and the caller's 'margin'), loads the car's matrix after applying 'mtx', transforms the box
 * points and the six template planes at D_006A4208, and returns func_003FDCF0(planes) != 0. The whole test runs
 * inside two scope objects: one brackets func_004A0690/func_004A06F0, the other pushes and pops the matrix stack
 * (func_004A53F8/func_004A5400). */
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
extern "C" void func_004A0690(void);
extern "C" void func_004A06F0(void);
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004A7698(void *);
extern "C" void func_004A7844(float, float, float);
extern "C" void func_004A79B0(float);
extern "C" void func_004A7988(float);
extern "C" void func_004A79D8(float);
extern "C" void func_004A7AA8(Vec4 *, Vec4 *);
extern "C" float func_003FDD30(Vec4 *, Vec4 *);
extern "C" int func_003FDCF0(Vec4 *);
extern "C" Vec4 D_006A4208[6];

struct RenderLock {
    RenderLock() { func_004A0690(); }
    ~RenderLock() { func_004A06F0(); }
};
struct MatrixScope {
    MatrixScope() { func_004A53F8(); }
    ~MatrixScope() { func_004A5400(); }
};

extern "C" int func_003FE0A8(Obj *self, void *mtx, float margin)
{
    void *car = self->car;
    RenderLock lock;
    MatrixScope scope;
    float front = func_003F3708(car) + 0.1f + margin;
    float rear = func_003F3720(car) + 0.1f + margin;
    float w = func_003F3738(car) * 0.5f + 0.15f + margin;
    float h = func_003F3748(car) + 0.08f + margin;
    func_004A7454();
    func_004A7698(mtx);
    func_004A7844(func_00344798(car, 0.0f), func_003447F8(car, 0.0f), func_00344828(car, 0.0f));
    func_004A79B0(func_003448B8(car, 0.0f) * 0x1.ca5dcp+5f);
    func_004A7988(func_00344858(car, 0.0f) * 0x1.ca5dcp+5f);
    func_004A79D8(-func_00344888(car, 0.0f) * 0x1.ca5dcp+5f);

    Vec4 planes[6];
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
        func_004A7AA8(p, &D_006A4208[i]);
        p->w = -func_003FDD30(p, &out[i]);
    }
    return func_003FDCF0(planes) != 0;
}
