extern "C" void mActorHandle__initRetained(void *, void *);
extern "C" void mActorHandle__destroy(void *, int);
extern "C" void mActor__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int) throw();
extern "C" void mWidget__initHandleFromCast(void *, void *) throw();
extern "C" void func_00266D20(int, void *, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(int);
extern "C" void MWidget__set_actor(void *unused, void *arg1, int n, int *arg3) {
    int buf[4];
    int temp[4];
    int zero[4];
    if (n > 0) {
        int value = 0;
        if (n >= 2) {
            hInt__initHandleFromCast(buf, arg3 + 1);
            value = adhoc__readWordAt0x10_002FE250(buf[0]);
            HInt__dtor(buf, 2);
        }
        mWidget__initHandleFromCast(buf, arg1);
        if (*arg3 == 0) {
            int *p = temp;
            int obj = buf[0];
            zero[0] = 0;
            mActorHandle__initRetained(p, zero);
            func_00266D20(obj, p, value);
            mActorHandle__destroy(p, 2);
        } else {
            int *p = temp;
            mActor__initHandleFromCast(p, arg3);
            func_00266D20(buf[0], p, value);
            mActorHandle__destroy(p, 2);
        }
        mWidgetHandle__destroy(buf, 2);
    }
}
