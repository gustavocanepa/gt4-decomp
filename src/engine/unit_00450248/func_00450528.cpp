/* Forwards to func_004992F8 for the object's asset, if it has one: the animation tracks with this key
   (every track when key < 0) each lose one stop. */
struct Obj;

struct SomeStruct {
    char pad[0x1C];
    Obj *unk1C;
};

extern "C" void func_004992F8(Obj *, int key);

extern "C" void func_00450528(SomeStruct *arg0, int key) {
    if (arg0 != 0) {
        Obj *obj = arg0->unk1C;
        if (obj != 0) {
            func_004992F8(obj, key);
        }
    }
}
