extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void hFloat__ctor(void *obj, float arg1);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void adhoc__boxFloat(void *result, float value) {
    void *destination = result;
    void *object = adhoc__allocateAligned(0x14, 4, "RefCounter");
    hFloat__ctor(object, value);
    void *boxedObject = object;
    RefHandle__initRetained_00309348(destination, &boxedObject);
}
