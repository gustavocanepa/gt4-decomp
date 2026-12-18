/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { char pad[0x92A8]; int values[4]; };
extern "C" unsigned char race__readU8At0x544(void *) throw();
extern "C" int func_003CF820(void *) throw();
extern "C" int race__forwardToPitmen_isValid(Obj *) throw();
extern "C" int race__readWordAt0x967C(Obj *);
extern "C" int func_003D2A68(Obj *self,void *obj) {
    int index=race__readU8At0x544(obj);
    if(self->values[index]) return 1;
    if(race__readWordAt0x967C(self)) return 1;
    if(race__forwardToPitmen_isValid(self)) return func_003CF820(obj);
    return 1;
}
