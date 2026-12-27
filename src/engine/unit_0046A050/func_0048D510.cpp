struct Quat;

extern "C" void func_0048D530(Quat *out, const Quat *a, const Quat *b);

/* q = r * q */
extern "C" void func_0048D510(Quat *q, const Quat *r)
{
    func_0048D530(q, r, q);
}
