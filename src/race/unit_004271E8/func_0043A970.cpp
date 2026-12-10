struct B { long long a[0x2D7]; };
struct H { int v; };
struct O { char pad[0x38CB0]; int first; };
extern "C" void func_0043A970(O *self, B *src) {
    B *dst = (B *)&self->first;
    if (src != dst) {
        H saved = *(H *)&self->first;
        *dst = *src;
        *(H *)&self->first = saved;
    }
}
