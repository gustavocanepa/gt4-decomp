/* compiler: ee-gcc2.96-no-strict-aliasing */
// Spherical interpolation of two unit quaternions. The 16-byte representation
// is also used by the rotation and vector-add routines in this library.
typedef unsigned int Quadword __attribute__((mode(TI)));

struct Quaternion;
extern "C" void func_0048D3E0(Quaternion *out, const Quaternion *left,
                             const Quaternion *right);
extern "C" float func_0057D2B8(float angle) throw();  // sine
extern "C" float func_0059D2A0(float value);          // arcsine

static inline float min_s(float a, float b)
{
    float result;
    __asm__("min.s %0, %1, %2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline float max_s(float a, float b)
{
    float result;
    __asm__("max.s %0, %1, %2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

struct Quaternion {
    union {
        Quadword bits;
        struct { float x, y, z, w; };
        float component[4];
    };

    Quaternion(float xValue, float yValue, float zValue, float wValue)
        : x(xValue), y(yValue), z(zValue), w(wValue) {}

    Quaternion(const Quaternion &other) { bits = other.bits; }
    Quaternion &operator=(const Quaternion &other) {
        bits = other.bits;
        return *this;
    }

    const float &operator[](const int &index) const { return component[index]; }

    Quaternion operator-() const {
        Quaternion opposite(-(*this)[0], -(*this)[1], -(*this)[2], -(*this)[3]);
        return opposite;
    }

    Quaternion &operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return *this;
    }

    Quaternion operator*(float scale) const {
        Quaternion product(*this);
        product *= scale;
        return product;
    }

    Quaternion operator+(const Quaternion &other) const {
        Quaternion sum(*this);
        func_0048D3E0(&sum, &sum, &other);
        return sum;
    }

    float dot(const Quaternion &other) const {
        float bx = other.x, ax = x;
        float by = other.y, ay = y;
        float bz = other.z, az = z;
        float bw = other.w, aw = w;
        return ax * bx + ay * by + az * bz + aw * bw;
    }
};

extern "C" void func_00488E28(Quaternion *out, const Quaternion *from,
                             const Quaternion *to, float t)
{
    if (t == 0.0f) {
        *out = *from;
        return;
    }
    if (t == 1.0f) {
        *out = *to;
        return;
    }
    float cosine = from->dot(*to);
    if (cosine < 0.0f) {
        // Opposite signs describe the same rotation. Take the shorter arc.
        Quaternion opposite = -*to;
        func_00488E28(out, from, &opposite, t);
        return;
    }
    float angle = 0x1.921fb4p+0f - func_0059D2A0(min_s(max_s(cosine, -1.0f), 1.0f));
    float sine = func_0057D2B8(angle);
    if (sine != 0.0f) {
        float reciprocal = 1.0f / sine;
        float fromWeight = func_0057D2B8(angle * (1.0f - t)) * reciprocal;
        float toWeight = func_0057D2B8(angle * t) * reciprocal;
        *out = *from * fromWeight + *to * toWeight;
    } else {
        *out = *from;
    }
}
