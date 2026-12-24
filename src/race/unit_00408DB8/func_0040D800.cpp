/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Finds the nearest other car (by squared distance between the positions read with
 * func_00344798/func_003447F8/func_00344828 at time 0) among the conductor's cars that
 * are not retired, fills the relative view of it (func_0040D618) and returns it; 0 when
 * there is no conductor, this car is retired or no other car qualifies. */
typedef float f32;
typedef unsigned char u8;
typedef int s32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &v) { x = v[0]; y = v[1]; z = v[2]; }
    f32 &operator[](int i) { return (&x)[i]; }
    f32 operator[](int i) const { return (&x)[i]; }
    Vec3 &operator-=(const Vec3 &v) { (*this)[0] -= v.x; (*this)[1] -= v.y; (*this)[2] -= v.z; return *this; }
    Vec3 operator-(const Vec3 &v) const { Vec3 r(*this); r -= v; return r; }
    f32 length2() const { return x * x + y * y + z * z; }
};

struct CarState { char pad[0x440]; u8 id; u8 retired; };
struct Car { char pad[0x104]; CarState state; CarState &getState() { return state; } };
struct Conductor { char pad[0xF8A0]; s32 count; };
struct Out;

extern "C" f32 func_00344798(Car *, f32);
extern "C" f32 func_003447F8(Car *, f32);
extern "C" f32 func_00344828(Car *, f32);
extern "C" Car *func_0034C190(Conductor *, s32);
extern "C" int func_0040D618(Out *, Car *, Car *);

extern "C" Car *func_0040D800(Out *out, Car *self, Conductor *cond)
{
    CarState &state = self->getState();
    s32 retired = state.retired;
    if (!cond || retired)
        return 0;

    s32 myId = state.id;
    Vec3 pos;
    Vec3 myPos;
    myPos[0] = func_00344798(self, 0.0f);
    myPos[1] = func_003447F8(self, 0.0f);
    myPos[2] = func_00344828(self, 0.0f);
    f32 best = 0.0f;
    s32 bestId = 0;
    s32 found = 0;
    for (s32 i = 0; i < cond->count; i++) {
        Car *car = func_0034C190(cond, i);
        s32 id = car->getState().id;
        if (id == myId || car->getState().retired)
            continue;
        pos[0] = func_00344798(car, 0.0f);
        pos[1] = func_003447F8(car, 0.0f);
        pos[2] = func_00344828(car, 0.0f);
        f32 dist = (myPos - pos).length2();
        if (!found || dist < best) {
            bestId = id;
            found = 1;
            best = dist;
        }
    }
    if (!found)
        return 0;
    Car *car = func_0034C190(cond, bestId);
    func_0040D618(out, self, car);
    return car;
}
