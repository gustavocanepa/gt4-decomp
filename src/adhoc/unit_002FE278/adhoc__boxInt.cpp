extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void hInt__ctor(void *obj, void *arg1);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void adhoc__boxInt(void *result, void *value) {
    void *destination = result;
    void *payload = value;
    void *object = adhoc__allocateAligned(0x14, 4, "RefCounter");
    hInt__ctor(object, payload);
    void *boxedObject = object;
    RefHandle__initRetained_00309348(destination, &boxedObject);
}
