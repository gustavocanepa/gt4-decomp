extern void func_00497F48(int, int, float, float, float);
extern void pglBlendFunc(int, float);
extern void pglDepthMask(int);
extern void func_004A53F8(void);
extern void func_004A5400(void);
extern void func_004A747C(void);
extern void func_004A74A0(void);
extern void func_004A7844(float, float, float);
extern void func_004A7890(float, float, float);
extern void func_004AB040(int);
void func_004985F8(int a, float *v, int c, float s, float x, float y, float z) {
    pglDepthMask(0);
    func_004A53F8();
    func_004A74A0();
    func_004A7844(v[0], v[1], v[2]);
    func_004A747C();
    pglBlendFunc(0x48, 0.0f);
    func_004A7890(s, s, s);
    func_004AB040(5);
    func_00497F48(a, c, x, y, z);
    func_004A5400();
    pglDepthMask(1);
}
