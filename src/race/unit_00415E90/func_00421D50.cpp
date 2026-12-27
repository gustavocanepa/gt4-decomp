/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u128 __attribute__((mode(TI)));
struct V {
    float x, y, z, w;
    V() {}
    V(const V &o) { *(u128 *)this = *(const u128 *)&o; }
} __attribute__((aligned(16)));
struct Quat;
extern "C" void func_00487210(const Quat *q, V *out);
extern "C" V func_00421D50(const Quat *q) {
    V r;
    func_00487210(q, &r);
    return r;
}
