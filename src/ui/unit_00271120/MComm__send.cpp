/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void mCommHandle__destroy(void *, int) throw();
extern "C" void mComm__initHandleFromCast(void *, void *) throw();
extern "C" int func_00271D10(int, char *, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, int);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char **adhoc__add0x10ToInput_00314920(int);
extern "C" char *func_00314AD8(int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MComm__send(int *dst, void *src, int n, void *arg) {
    int buf0[4];
    int buf1[4];
    if (n > 0) {
        hString__initHandleFromCast(buf0, arg);
        int *p = buf1;
        mComm__initHandleFromCast(p, src);
        int obj = *p;
        char *data = func_00314AD8(buf0[0]);
        int result = func_00271D10(obj, data, *(int *)(*adhoc__add0x10ToInput_00314920(buf0[0]) - 16));
        mCommHandle__destroy(p, 2);
        adhoc__boxInt(p, result != 0);
        if (dst != p) {
            int nv = *p;
            if (nv) RefCounter__retain(nv);
            int old = *dst;
            if (old) RefCounter__release(old);
            *dst = nv;
        }
        HInt__dtor(p, 2);
        hStringHandle__destroy(buf0, 2);
    }
}
