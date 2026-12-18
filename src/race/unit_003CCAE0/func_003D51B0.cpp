/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
typedef unsigned long u64;

/* Four floats read back from a VU0 register. */
union VuOut {
    u64 d[2];
    float f[4];
};

/* (buf) = $vfN, stored as two unaligned doublewords (the original's VU0 read macro). */
#define VU_READ(n, buf) do { u64 _lo, _hi; __asm__ volatile("vnop"); __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(_lo)); __asm__("pcpyud %0, %1, %1" : "=r"(_hi) : "r"(_lo)); __asm__ volatile("usd %1, %0" : "=m"((buf).d[0]) : "r"(_lo)); __asm__ volatile("usd %1, %0" : "=m"((buf).d[1]) : "r"(_hi)); } while (0)

extern "C" void func_003D49D0(char *self, int renderArg, int model, int arg3, int arg4, char *extra);
extern "C" void func_003D4AA8(char *self, float *a, float *b);
extern "C" void RaceEntryCar__update(int mode);
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A60E0(float r, float g, float b, float a);
extern "C" void pglVariableColorOffset(float r, float g, float b, float a);
extern "C" void func_004A7844(float x, float y, float z);
extern "C" void func_004A79B0(float angle);

extern "C" void func_003D51B0(char *self, int index, int renderArg, int **table, int arg4, int arg5,
                              float x, float y, float z, float angle) {
    if (table != 0 && *table != 0) {
        func_004A53F8();
        func_004A7844(x, y, z);
        func_004A79B0(angle * (180.0f / 3.14f));
        union VuOut m;
        VU_READ(31, m);
        float depth = -m.f[2];
        if (depth != 0.0f) {
            RaceEntryCar__update(1);
            union VuOut n;
            VU_READ(28, n);
            float scale = n.f[0];
            RaceEntryCar__update(0);
            if (__builtin_fabsf(scale / depth) > 0.025f) {
                int i;
                int off = index * 16;
                for (i = 0; i < 4; i++) {
                    char *p = self + i * 0x74;
                    if (*(int *)(p + 0x2C) != 0) {
                        float a, b;
                        func_004A53F8();
                        func_003D4AA8(p, &a, &b);
                        int model = *(int *)((char *)*table + off + 12);
                        a = a * 0.1f;
                        func_004A60E0(a, a, a, 1.0f);
                        pglVariableColorOffset(0.079f, 0.079f, 0.079f, 0.0f);
                        func_003D49D0(p, renderArg, model, arg4, arg5, self + 0x1D0);
                        func_004A5400();
                    }
                    off += 4;
                }
            }
        }
        func_004A5400();
    }
}



