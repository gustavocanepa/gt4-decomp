/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void func_00251998(void *a, int b);
extern "C" void acquireLock(int a);
extern "C" void releaseLock(int a);
extern "C" void func_005DD168(void *a);

extern "C" void mUpdateContext__virtual_66(char *arg0) {
    char *s1 = arg0 + 0xE8;
    func_00251998(arg0, 0);
    acquireLock((int)s1);
    func_005DD168(arg0 + 0x10);
    releaseLock((int)s1);
}
