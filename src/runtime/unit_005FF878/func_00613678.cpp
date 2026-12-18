extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);

struct Lock {
    int w[4];
};

struct LockGuard {
    Lock *lock;
    LockGuard(Lock *l) : lock(l) { acquireLock(l); }
    ~LockGuard() { releaseLock(lock); }
};

struct List {
    int head;
    int count;
    int tail;
    char pad[0x1C - 0xC];
    Lock lock;
    void clear() __asm__("func_00613678");
};

void List::clear() {
    LockGuard guard(&lock);
    head = 0;
    count = 0;
    tail = 0;
}
