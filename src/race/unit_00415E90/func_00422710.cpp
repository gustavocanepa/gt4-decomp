/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inferred: one integration step of an orientation quaternion by an angular velocity,
 * q = a * (v (x) q) + b * q, where v is the pure quaternion (v, 0) and (x) the Hamilton product;
 * the result is built in a 16-byte temporary and stored with one quadword copy. */
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec3 { float x, y, z; };
union Quat {
    struct { float x, y, z, w; } c;
    u128 q;
};

extern "C" Quat *func_00422710(Quat *q, const Vec3 *v, float a, float b) {
    float x = q->c.x;
    float z = q->c.z;
    float vx = v->x;
    float w = q->c.w;
    float vz = v->z;
    float y = q->c.y;
    float vy = v->y;

    float bx = b * x;
    float by = b * y;
    float bz = b * z;
    float bw = b * w;

    float px = w * vx - y * vz + z * vy;
    float py = w * vy + x * vz - z * vx;
    float pz = -x * vy + y * vx + w * vz;
    float pw = -x * vx - y * vy - z * vz;

    Quat t;
    t.c.x = a * px + bx;
    t.c.y = a * py + by;
    t.c.z = a * pz + bz;
    t.c.w = a * pw + bw;
    q->q = t.q;
    return q;
}
