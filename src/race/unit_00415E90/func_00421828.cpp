/* compiler: ee-gcc2.96-no-strict-aliasing */
/* func_00421828: Bezier control points of a cubic over [t0, t1]. For a non-empty interval the
   cubic is re-based at t0 (func_00421B48), scaled to the unit interval (func_00421BB8) and
   converted to four control points (func_004216A8). For t0 == t1 the segment is a single point:
   all four control points take the cubic's value at t0. */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Cubic {
    union {
        f32 v[4];
        u128 q;
    };
    Cubic() {}
    Cubic(const Cubic &p) { q = p.q; }
    Cubic &operator=(const Cubic &p) {
        q = p.q;
        return *this;
    }
    f32 &operator[](int i) { return v[i]; }
};

struct ControlPoints { f32 v[4]; f32 &operator[](int i) { return v[i]; } };

extern "C" Cubic func_00421B48(const Cubic *, f32);
extern "C" Cubic func_00421BB8(const Cubic *, f32);
extern "C" void func_004216A8(ControlPoints *, const Cubic *);
extern "C" f32 func_00421BF8(const Cubic *, f32);

extern "C" void func_00421828(ControlPoints &out, const Cubic *in, f32 t0, f32 t1) {
    if (t1 != t0) {
        Cubic c = func_00421B48(in, t0);
        c = func_00421BB8(&c, 1.0f / (t1 - t0));
        func_004216A8(&out, &c);
    } else {
        out[0] = func_00421BF8(in, t0);
        out[1] = out[0];
        out[2] = out[0];
        out[3] = out[0];
    }
}
