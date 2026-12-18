/* dynamic_cast<D &>(*o).method(): func_005C0F40 (__dynamic_cast_2) with the type_info functions
   typeInfo__GranTurismo4__GameObjectPS2 / typeInfo__GranTurismo4__GameObjectBase, bad_cast (exception__structor_2) when it fails, then the virtual call
   at slot 0x88 of the result. Written out by hand like hFileIO__tryAssignHandle. */
struct VEntry {
    short delta;
    short index;
    void *fn;
};

struct Obj {
    char pad[0x64];
    VEntry *vtbl;
};

extern "C" char typeInfo__GranTurismo4__GameObjectPS2[];
extern "C" char typeInfo__GranTurismo4__GameObjectBase[];
extern "C" Obj *__dynamic_cast_2(void *tf, void *target, int boff, void *top, void *src, Obj *o);
extern "C" void exception__structor_2(void) __attribute__((noreturn));

extern "C" void func_00100FC0(Obj *o) {
    VEntry *e = o->vtbl;
    Obj *d = __dynamic_cast_2(e->fn, typeInfo__GranTurismo4__GameObjectPS2, 0, (char *)o + e->delta, typeInfo__GranTurismo4__GameObjectBase, o);
    if (d == 0)
        exception__structor_2();
    VEntry *v = &d->vtbl[17];
    ((void (*)(void *))v->fn)((char *)d + v->delta);
}
