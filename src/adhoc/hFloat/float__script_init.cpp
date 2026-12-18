/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef short s16;
typedef int s32;
typedef float f32;

struct RefCounter;
struct ConversionEntry {
    s16 delta;
    s16 pad;
    f32 (*fn)(void *);
};
struct ArgumentObject {
    char pad0[4];
    ConversionEntry *vtbl;
};
struct ArgumentHandle {
    ArgumentObject *obj;
};

extern "C" void hFloat__initHandleFromCast(s32 *buf) throw();
extern "C" void HFloat__dtor(s32 *buf, s32 arg1) throw();
extern "C" void adhoc__writeFloatAt0x10(s32 arg0, f32 arg1);
extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void float__script_init(s32 *returnSlot, s32 receiver, s32 argc, ArgumentHandle *argv) {
    s32 handle[4];
    s32 object;
    s32 oldObject;
    if (argc == 1) {
        hFloat__initHandleFromCast(handle);
        object = handle[0];
        ArgumentObject *obj = argv->obj;
        ConversionEntry *entry = obj->vtbl + 12;
        f32 converted = entry->fn((char *)obj + entry->delta);
        adhoc__writeFloatAt0x10(object, converted);
        HFloat__dtor(handle, 2);
    }
    RefHandle__initEmpty_0030BB18(handle);
    if (returnSlot != handle) {
        object = handle[0];
        if (object != 0) {
            RefCounter__retain((RefCounter *)object);
        }
        oldObject = *returnSlot;
        if (oldObject != 0) {
            RefCounter__release((RefCounter *)oldObject);
        }
        *returnSlot = object;
    }
    RefHandle__destroy_00309378(handle, 2);
}
