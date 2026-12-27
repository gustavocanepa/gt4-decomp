extern "C" void func_004C4070(void *, const void *, unsigned);

/* Intersects two sets of position codes; a missing one allows everything. */
extern "C" void func_004C9428(unsigned *out, unsigned *a, unsigned *b) {
    if (!a) {
        func_004C4070(out, b, 40);
        return;
    }
    if (!b) {
        func_004C4070(out, a, 40);
        return;
    }
    for (int i = 9; i != -1; --i) {
        unsigned x = *a++;
        unsigned y = *b++;
        *out++ = x & y;
    }
}
