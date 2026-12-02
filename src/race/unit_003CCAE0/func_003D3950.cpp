/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;

/* A point steered toward a target in the plane: a spring pulls the velocity toward the target,
   damping holds it back, the speed is capped at 1.25 * speed, and the heading advances with the
   distance covered. The 2D vector reads its own components through X()/Y() and writes the fields,
   which is what puts loads on the component address registers and stores on this + offset. */

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 a, f32 b) : x(a), y(b) {}
    Vec2(const Vec2 &v) : x(v.X()), y(v.Y()) {}
    void set(f32 a, f32 b) { x = a; y = b; }
    Vec2 &operator=(const Vec2 &v) { x = v.x; y = v.y; return *this; }
    f32 &X() { return x; }
    f32 &Y() { return y; }
    const f32 &X() const { return x; }
    const f32 &Y() const { return y; }
    Vec2 &operator+=(const Vec2 &v) { x = X() + v.X(); y = Y() + v.Y(); return *this; }
    Vec2 &operator-=(const Vec2 &v) { x = X() - v.X(); y = Y() - v.Y(); return *this; }
    Vec2 &operator*=(f32 s) { x *= s; y *= s; return *this; }
    Vec2 operator-(const Vec2 &v) const { Vec2 r = *this; r -= v; return r; }
    Vec2 operator*(f32 s) const { Vec2 r = *this; r *= s; return r; }
    f32 lengthSq() const { return x * x + y * y; }
};

struct Mover {
    char pad00[0x3C];
    Vec2 pos;          /* 0x3C */
    Vec2 vel;          /* 0x44 */
    char pad4C[0x68 - 0x4C];
    f32 heading;       /* 0x68 */
    char pad6C[4];
    f32 time;          /* 0x70 */
};

static inline f32 rsqrt_s(f32 one, f32 s)
{
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(one), "f"(s));
    return r;
}

static inline f32 sqrt_s(f32 x)
{
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern "C" f32 func_003D3618(f32 angle, f32 a, f32 b);

extern "C" int func_003D3950(Mover *self, int *state, f32 dt, f32 tx, f32 ty, f32 speed)
{
    Vec2 force(0.0f, 0.0f);
    self->time += dt;
    Vec2 target(tx, ty);
    if (self->time >= 20.0f)
        self->pos.set(tx, ty);
    else if (self->time >= 10.0f)
        *state = 1;
    else
        *state = 0;

    Vec2 d = target - self->pos;
    if (d.lengthSq() < 0x1.47ae1p-9f)
        return 1;

    f32 maxSpeed = speed * 1.25f;
    force += (target - self->pos) * 25.0f * speed * speed;
    force -= self->vel * 10.0f * speed;
    self->vel += force * dt;
    f32 len2 = self->vel.lengthSq();
    if (len2 > maxSpeed * maxSpeed) {
        f32 inv = rsqrt_s(1.0f, len2);
        self->vel *= inv;
        self->vel = self->vel * maxSpeed;
    }
    f32 turn = sqrt_s(len2) / 0x1.5f5598p+0f;
    self->pos += self->vel * dt;
    self->heading += turn * dt;
    self->heading = func_003D3618(self->heading, 1.0f, 0.0f);
    return 0;
}
