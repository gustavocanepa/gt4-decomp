extern "C" char D_00631880[];
extern "C" char D_006318B0[];
extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_0057CC80(void *list, void *item);

extern "C" void func_004ACE08(void *item) {
    void *lock = D_00631880;
    acquireLock(lock);
    func_0057CC80(D_006318B0, item);
    releaseLock(lock);
}
