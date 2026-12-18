extern char D_00846918[];
extern "C" void acquireLock(void *);
extern "C" void func_00461D08(void);
extern "C" void releaseLock(void *);

extern "C" void func_00462200(void) {
    acquireLock(D_00846918);
    func_00461D08();
    releaseLock(D_00846918);
}
