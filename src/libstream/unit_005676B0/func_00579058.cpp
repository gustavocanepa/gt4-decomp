struct S { char pad[0xC]; char lock[1]; };

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_0057CB00(S *arg0, void *arg1);

extern "C" void func_00579058(S *arg0, void *arg1) {
    void *lock = &arg0->lock;
    acquireLock(lock);
    func_0057CB00(arg0, arg1);
    releaseLock(lock);
}
