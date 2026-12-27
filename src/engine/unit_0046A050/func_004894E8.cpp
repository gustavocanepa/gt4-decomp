struct Matrix;
struct Vec;

extern "C" void func_0048EB10(const Matrix *m, float *out, const Vec *v);

/* func_0048EB10 with the result first. */
extern "C" void func_004894E8(float *out, const Matrix *m, const Vec *v)
{
    func_0048EB10(m, out, v);
}
