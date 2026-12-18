extern "C" void race__writeWordAt0x0_003335F0(void *self, int a);
extern "C" void func_003335F8(void *self, int b, int c, int d, int e, float g, int f);

extern "C" void func_00333560(void *self, int a, int b, int c, int d, int e, float g, int f) {
    race__writeWordAt0x0_003335F0(self, a);
    func_003335F8(self, b, c, d, e, g, f);
}
