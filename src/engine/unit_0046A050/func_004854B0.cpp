extern "C" void *pglAllocatePacket(int);

struct Pool {
    int a;
    int count;
    void *head;
    void *base;
    Pool(int a, int count) __asm__("func_004854B0");
};

Pool::Pool(int a_, int count_) {
    a = a_;
    count = count_;
    head = pglAllocatePacket((count_ * 24 + 15) >> 4);
    base = head;
}
