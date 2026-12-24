/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Params { char pad[0xB8]; s32 b8; s32 bc; s32 c0; s32 c4; };
struct Body; struct Grip; struct Vec; struct Result; struct Debug;
extern "C" {
s32 func_0041CB20(Params *, Body *, Grip *, const Vec *, Result *, Debug *) throw();
s32 func_0041D140(Params *, s32, s32, s32, s32, s32) throw();
s32 func_0041E678(Params *, s32, s32, s32, s32, s32) throw();
s32 func_0041EFE0(Params *, s32, s32, s32, s32, s32) throw();
s32 func_0041F560(Params *o, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    if (o->b8 != 0 && func_0041CB20(o, (Body *)a1, (Grip *)a2, (const Vec *)a3, (Result *)a4, (Debug *)a5) != 1) return 0;
    if (o->bc != 0 && func_0041D140(o, a1, a2, a3, a4, a5) != 1) return 0;
    if (o->c0 != 0 && func_0041E678(o, a1, a2, a3, a4, a5) != 1) return 0;
    if (o->c4 != 0 && func_0041EFE0(o, a1, a2, a3, a4, a5) != 1) return 0;
    return 1;
}
}
