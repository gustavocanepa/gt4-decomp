extern "C" void *func_00326750(int size, int align, const char *name);
extern "C" void hInt__ctor(void *obj, void *arg1);
extern "C" void func_00309348(void *arg0, void *arg1);

extern "C" void adhoc__boxInt(void *result, void *value) {
    void *destination = result;
    void *payload = value;
    void *object = func_00326750(0x14, 4, "RefCounter");
    hInt__ctor(object, payload);
    void *boxedObject = object;
    func_00309348(destination, &boxedObject);
}
