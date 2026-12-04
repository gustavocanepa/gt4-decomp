/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Vec3 { float x, y, z; };
struct Mat44 { float m[4][4]; };
struct Mat33 { float m[3][3]; };

extern "C" void func_003E2140(Vec3 *out, Vec3 *a, Vec3 *b);

inline float inverseRoot(float a, float b) { float r; __asm__("rsqrt.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
inline float squareRoot(float a) { float r; __asm__("sqrt.s %0,%1" : "=f"(r) : "f"(a)); return r; }

extern "C" void func_003E2268(Mat44 *out, Vec3 *from, Vec3 *to) {
    Vec3 a, b, axis;
    Mat33 o;
    float ia = inverseRoot(1.0f, from->x * from->x + from->y * from->y + from->z * from->z);
    float ib = inverseRoot(1.0f, to->x * to->x + to->y * to->y + to->z * to->z);
    a.x = from->x * ia;
    a.y = from->y * ia;
    a.z = from->z * ia;
    b.x = to->x * ib;
    b.y = to->y * ib;
    b.z = to->z * ib;
    float c = a.x * b.x + a.y * b.y + a.z * b.z;
    func_003E2140(&axis, &a, &b);
    float s = squareRoot(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    float inv = 1.0f / s;
    axis.x *= inv;
    axis.y *= inv;
    axis.z *= inv;
    if (s == 0.0f) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][0] = 1.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        out->m[2][3] = 0.0f;
        out->m[3][0] = 0.0f;
        out->m[3][1] = 0.0f;
        out->m[3][2] = 0.0f;
        out->m[3][3] = 1.0f;
        return;
    }
    float x = axis.x, y = axis.y, z = axis.z;
    o.m[0][0] = x * x;
    o.m[0][1] = x * y;
    o.m[0][2] = x * z;
    o.m[1][0] = y * x;
    o.m[1][1] = y * y;
    o.m[1][2] = y * z;
    o.m[2][0] = z * x;
    o.m[2][1] = z * y;
    o.m[2][2] = z * z;
    out->m[0][0] = o.m[0][0] + c * (1.0f - o.m[0][0]) + s * 0.0f;
    out->m[0][1] = o.m[0][1] + c * (0.0f - o.m[0][1]) + s * z;
    out->m[0][2] = o.m[0][2] + c * (0.0f - o.m[0][2]) + s * -y;
    out->m[0][3] = 0.0f;
    out->m[1][0] = o.m[1][0] + c * (0.0f - o.m[1][0]) + s * -z;
    out->m[1][1] = o.m[1][1] + c * (1.0f - o.m[1][1]) + s * 0.0f;
    out->m[1][2] = o.m[1][2] + c * (0.0f - o.m[1][2]) + s * x;
    out->m[1][3] = 0.0f;
    out->m[2][0] = o.m[2][0] + c * (0.0f - o.m[2][0]) + s * y;
    out->m[2][1] = o.m[2][1] + c * (0.0f - o.m[2][1]) + s * -x;
    out->m[2][2] = o.m[2][2] + c * (1.0f - o.m[2][2]) + s * 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}
