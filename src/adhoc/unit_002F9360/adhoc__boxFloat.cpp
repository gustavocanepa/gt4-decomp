extern "C" void *func_00326750(int size, int align, const char *name);
extern "C" void hFloat__ctor(void *obj, float arg1);
extern "C" void func_00309348(void *arg0, void *arg1);

extern "C" void adhoc__boxFloat(void *result, float value) {
    void *destination = result;
    void *object = func_00326750(0x14, 4, "RefCounter");
    hFloat__ctor(object, value);
    void *boxedObject = object;
    func_00309348(destination, &boxedObject);
}
