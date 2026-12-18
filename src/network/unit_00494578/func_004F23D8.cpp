/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void acquireLock(int);
extern "C" void releaseLock(int);
extern "C" void func_0060EC38(void *, int);
extern "C" int func_004F23D8(int arg0) {
    int p = arg0 + 0x198;
    int lock = arg0 + 8;
    if (*(int *)(p + 8) == 0) return 0;
    acquireLock(lock);
    int *entry = (int *)p + *(int *)(p + 4);
    int r = entry[3];
    func_0060EC38((void *)p, 1);
    releaseLock(lock);
    return r;
}
