/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Places a car's four wheel contact points: rotates fixed body offsets by the heading (func_0048AF20/func_0048A3B8),
 * adds the base position and reports each point plus two points 40% and 60% of the way to the wheel (func_003CA668).
 * When the wheel has side or forward force it pushes the two trailing points along the normalised wheel direction,
 * scaled down for short directions. The y component is read through a reference bound before the first call, and
 * 'i' is initialised at its declaration; both leave no code but give the original's store order before the call. */
typedef float f32;

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 a, f32 b) : x(a), y(b) {}
    Vec2(const Vec2 &v) : x(v.X()), y(v.Y()) {}
    void set(f32 a, f32 b) { X() = a; Y() = b; }
    Vec2 &operator=(const Vec2 &v) { x = v.x; y = v.y; return *this; }
    f32 &X() { return x; }
    f32 &Y() { return y; }
    const f32 &X() const { return x; }
    const f32 &Y() const { return y; }
    Vec2 &operator+=(const Vec2 &v) { x = X() + v.X(); y = Y() + v.Y(); return *this; }
    Vec2 &operator-=(const Vec2 &v) { x = X() - v.X(); y = Y() - v.Y(); return *this; }
    Vec2 &operator*=(f32 s) { x *= s; y *= s; return *this; }
    Vec2 operator+(const Vec2 &v) const { Vec2 r = *this; r += v; return r; }
    Vec2 operator-(const Vec2 &v) const { Vec2 r = *this; r -= v; return r; }
    f32 lengthSq() const { return x * x + y * y; }
};

struct Vec3 { f32 x, y, z; };

struct Wheel { Vec3 v[4]; };

struct Car {
    Wheel wheel[4];   /* 0x00 */
    f32 side[4];      /* 0xC0 */
    f32 fwd[4];       /* 0xD0 */
};

static inline f32 rsqrt_s(f32 one, f32 s)
{
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(one), "f"(s));
    return r;
}

static inline f32 lerp(f32 a, f32 b, f32 t) { return a * (1.0f - t) + b * t; }

extern "C" void func_0048AF20(f32 *q, f32 angle);
extern "C" void func_0048A3B8(const f32 *m, f32 *out, const f32 *v);
extern "C" void func_003CA668(Car *self, int wheel, int j, f32 x, f32 y, f32 z);

extern "C" void func_003CA698(Car *self, Vec3 *base, f32 angle, f32 height)
{
    f32 pt[12];
    f32 ofs[12];
    f32 out[12];
    f32 rot[4];
    Vec2 dir;
    f32 &dy = dir.Y();
    Vec2 p;
    Vec2 q;
    int i = 0;

    ofs[0] = -1.5f;   ofs[1] = 2.125f;  ofs[2] = 0.0f;
    ofs[3] = 1.5f;    ofs[4] = 2.125f;  ofs[5] = 0.0f;
    ofs[6] = -1.375f; ofs[7] = 2.125f;  ofs[8] = 0.0f;
    ofs[9] = 1.375f;  ofs[10] = 2.125f; ofs[11] = 0.0f;
    f32 *po = ofs;
    func_0048AF20(rot, angle);

    for (; i < 4; i++) {
        int k = i * 3;
        func_0048A3B8(rot, &out[k], &po[k]);
        f32 *px = &pt[k], *py = &pt[k + 1], *pz = &pt[k + 2];
        *px = base->x + out[k];
        *py = base->y + out[k + 1];
        *pz = base->z + out[k + 2];
        func_003CA668(self, i, 0, *px, *py, *pz);
        Vec3 *c = &self->wheel[i].v[3];
        func_003CA668(self, i, 1, lerp(*px, c->x, 0.4f), height + 0.02f,
                      lerp(*pz, c->z, 0.4f));
        func_003CA668(self, i, 2, lerp(*px, c->x, 0.6f), height + 0.02f,
                      lerp(*pz, c->z, 0.6f));

        if (self->side[i] != 0.0f || self->fwd[i] != 0.0f) {
            p.set(c[-3].x, c[-3].z);
            q.set(c->x, c->z);
            dir = q - p;
            f32 len2 = dir.lengthSq();
            if (len2 >= 0x1.a36e2cp-14f) {
                f32 inv = rsqrt_s(1.0f, len2);
                f32 a = self->side[i];
                f32 b = self->fwd[i];
                dir *= inv;
                if (len2 < 0x1.47ae1p-9f) {
                    f32 t = (len2 - 0x1.a36e2cp-14f) / 0x1.3a929ep-9f;
                    a *= t;
                    b *= t;
                }
                p.X() = dy * a;
                p.Y() = -dir.X() * a;
                q.X() = dir.X() * b;
                q.Y() = dy * b;
                f32 sx = p.X() + q.X();
                f32 sy = p.Y() + q.Y();
                c[-2].x += sx;
                c[-2].z += sy;
                c[-1].x += sx * 0.5f;
                c[-1].z += sy * 0.5f;
            }
        }
    }
}
