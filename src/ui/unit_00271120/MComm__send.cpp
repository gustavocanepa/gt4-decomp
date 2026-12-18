/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void func_00270EC8(void *, int) throw();
extern "C" void func_00270F20(void *, void *) throw();
extern "C" int func_00271D10(int, char *, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, int);
extern "C" void func_00312318(void *, int);
extern "C" void func_00312370(void *, void *);
extern "C" char **func_00314920(int);
extern "C" char *func_00314AD8(int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MComm__send(int *dst, void *src, int n, void *arg) {
    int buf0[4];
    int buf1[4];
    if (n > 0) {
        func_00312370(buf0, arg);
        int *p = buf1;
        func_00270F20(p, src);
        int obj = *p;
        char *data = func_00314AD8(buf0[0]);
        int result = func_00271D10(obj, data, *(int *)(*func_00314920(buf0[0]) - 16));
        func_00270EC8(p, 2);
        adhoc__boxInt(p, result != 0);
        if (dst != p) {
            int nv = *p;
            if (nv) RefCounter__retain(nv);
            int old = *dst;
            if (old) RefCounter__release(old);
            *dst = nv;
        }
        HInt__dtor(p, 2);
        func_00312318(buf0, 2);
    }
}
