extern "C" void mActorHandle__destroy(void *, int);
extern "C" void mWidgetHandle__destroy(void *, int) throw();
extern "C" void mWidget__initHandleFromCast(void *, void *) throw();
extern "C" void func_00266C18(void *, int, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MWidget__get_actor(int *dst, void *arg1, int n, void *arg3) {
    int buf[4];
    int temp[4];
    int value = 0;
    if (n > 0) {
        hInt__initHandleFromCast(buf, arg3);
        value = adhoc__readWordAt0x10_002FE250(buf[0]);
        HInt__dtor(buf, 2);
    }
    mWidget__initHandleFromCast(buf, arg1);
    int *p = temp;
    func_00266C18(p, buf[0], value);
    if (dst != p) {
        int v = *p;
        if (v) RefCounter__retain(v);
        int old = *dst;
        if (old) RefCounter__release(old);
        *dst = v;
    }
    mActorHandle__destroy(p, 2);
    mWidgetHandle__destroy(buf, 2);
}
