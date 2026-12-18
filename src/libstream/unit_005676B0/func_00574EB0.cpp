extern "C" void acquireLock();
extern "C" void func_00574E30(void *arg0);
extern "C" void releaseLock(void *arg0);

extern "C" void func_00574EB0(void *arg0) {
    void *s0 = arg0;
    acquireLock();
    func_00574E30(s0);
    releaseLock(s0);
}
