extern "C" void RefCounter__retain(void *arg0);
extern "C" void RefCounter__release(void *arg0);

extern "C" void func_005E8200(void **arg0, void **arg1, void **arg2) {
    void **it = arg0;
    if (it != arg1) {
        do {
            if (it != arg2) {
                void *val = *arg2;
                if (val != 0) {
                    RefCounter__retain(val);
                }
                void *old = *it;
                if (old != 0) {
                    RefCounter__release(old);
                }
                *it = val;
            }
            it += 1;
        } while (it != arg1);
    }
}
