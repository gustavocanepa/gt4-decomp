/* compiler: ee-gcc2.9-991111 */
struct H { int v; int w; };
extern int func_005224E8(struct H, struct H);
int func_00522388(volatile struct H a, volatile struct H b) {
    return func_005224E8(a, b);
}
