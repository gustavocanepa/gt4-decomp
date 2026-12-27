struct Quat;
struct Vec;

extern "C" void func_004887D8(void *out, const Vec *from, const Vec *to);
extern "C" void func_0048D510(Quat *q, const Quat *r);

/* Turns q by the rotation that takes `from` to `to`. */
extern "C" void func_00488948(Quat *q, const Vec *from, const Vec *to)
{
    char rotation[0x10];    /* a quaternion */
    func_004887D8(rotation, from, to);
    func_0048D510(q, (const Quat *)rotation);
}
