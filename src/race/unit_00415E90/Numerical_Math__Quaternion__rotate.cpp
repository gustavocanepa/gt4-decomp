/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u128 __attribute__((mode(TI)));
struct V {
    float x, y, z, w;
    V() {}
    V(const V &o) { *(u128 *)this = *(const u128 *)&o; }
} __attribute__((aligned(16)));
struct Quat;
extern "C" void func_00486FF8(const Quat *q, V *out, const V *v);
/* Returns v rotated by q. */
extern "C" V Numerical_Math__Quaternion__rotate(const Quat *q, const V *v) {
    V r;
    func_00486FF8(q, &r, v);
    return r;
}
