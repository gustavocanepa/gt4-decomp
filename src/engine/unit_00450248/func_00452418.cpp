extern "C" void pglMatrixMode(int mode);
extern "C" void func_004A53F8(void);
extern "C" void func_0049AB58(float a);
extern "C" void func_004A7844(float x, float y, float z);

extern "C" void func_00452418(float a, float b)
{
    pglMatrixMode(1);
    func_004A53F8();
    func_0049AB58(a);
    pglMatrixMode(0);
    func_004A53F8();
    func_004A7844(0.0f, b, 0.0f);
}
