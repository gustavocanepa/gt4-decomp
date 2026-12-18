struct Obj {
    char pad0[0xAC];
    int pending;
};

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_004AF3A0(Obj *o);

extern "C" void func_004AEEF8(Obj *o) {
    acquireLock(o);
    bool idle = o->pending == 0;
    releaseLock(o);
    if (!idle) {
        func_004AF3A0(o);
    }
}
