extern char D_008468E8[]; /* mutex */
extern "C" int func_00461448(void *obj);
extern "C" void acquireLock(void *mutex);
extern "C" void releaseLock(void *mutex);
extern "C" void func_004613F0(int index);

extern "C" void func_00461508(void *obj) {
    int index = -1;
    if (obj)
        index = func_00461448(obj);
    if (index >= 0) {
        acquireLock(D_008468E8);
        func_004613F0(index);
        releaseLock(D_008468E8);
    }
}
