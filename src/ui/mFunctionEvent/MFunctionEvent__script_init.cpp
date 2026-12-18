/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void mFunctionEventHandle__destroy(void *, int) throw();
extern "C" void mFunctionEvent__initHandleFromCast(void *, void *) throw();
extern "C" void func_0020D8D8(void *, int *);
extern "C" void func_0020D930(void *, unsigned int);
extern "C" void func_0020DA00(void *, int, int *);
extern "C" void hFunctionObjectHandle__destroy(void *, int);
extern "C" void hFunctionObject__initHandleFromCast(void *, void *);
extern "C" void MFunctionEvent__script_init(void *unused, void *src, int n, int *p) {
    void *handle[4];
    int value[4];
    if (n > 0) {
        int i = 1;
        mFunctionEvent__initHandleFromCast(handle, src);
        hFunctionObject__initHandleFromCast(value, p);
        func_0020D8D8(handle[0], value);
        func_0020D930(handle[0], n - 1);
        if (i < n) {
            ++p;
            do {
                func_0020DA00(handle[0], i - 1, p);
                ++i;
                ++p;
            } while (i < n);
        }
        hFunctionObjectHandle__destroy(value, 2);
        mFunctionEventHandle__destroy(handle, 2);
    }
}
