typedef struct { int w[15]; } Copy60;

extern "C" {
extern char D_0086F940[];
extern char D_0086FC80[];
void acquireLock(int a0);
void releaseLock(int a0);
}

extern "C" void func_00551A50(int arg0, Copy60 *arg1) {
    char *s0 = D_0086FC80 + arg0 * 0x6C;
    acquireLock((int)D_0086F940);
    *arg1 = *(Copy60 *)(s0 + 4);
    releaseLock((int)D_0086F940);
}
