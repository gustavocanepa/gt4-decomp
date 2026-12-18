/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" char D_008468E8[];
extern "C" char *D_008468E4;
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" int func_004616E8(int, int, float, int) throw();
extern "C" void func_0055C020(char *, int, float, float);
extern "C" void func_00461880(int a, float x, int b, float y, int c) {
    acquireLock(D_008468E8);
    if (func_004616E8(a, b, y, c)) {
        func_0055C020(D_008468E4, 0, 1.0f, x);
    }
    releaseLock(D_008468E8);
}
