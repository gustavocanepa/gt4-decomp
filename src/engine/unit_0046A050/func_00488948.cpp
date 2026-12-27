typedef unsigned int u128 __attribute__((mode(TI)));

struct Quat {
    union { u128 q; struct { float x, y, z, w; }; };
} __attribute__((aligned(16)));
struct Vec;

extern "C" void func_004887D8(Quat *out, const Vec *from, const Vec *to);
extern "C" void func_0048D510(Quat *q, const Quat *r);

/* Turns q by the rotation that takes `from` to `to`. */
extern "C" void func_00488948(Quat *q, const Vec *from, const Vec *to)
{
    Quat rotation;
    func_004887D8(&rotation, from, to);
    func_0048D510(q, &rotation);
}
