/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Params { char pad[0xB8]; s32 b8; s32 bc; s32 c0; s32 c4; };
struct Body; struct Grip; struct Vec; struct Result; struct Debug;
extern "C" {
s32 func_0041CB20(Params *, Body *, Grip *, const Vec *, Result *, Debug *) throw();
s32 func_0041D140(Params *, Body *, Grip *, const Vec *, Result *, Debug *) throw();
s32 func_0041E678(Params *, Body *, Grip *, const Vec *, Result *, Debug *) throw();
s32 func_0041EFE0(Params *, Body *, Grip *, const Vec *, Result *, Debug *) throw();
/* Poses each part of the driver that is switched on; stops at the first one that fails. */
s32 func_0041F560(Params *o, Body *body, Grip *grip, const Vec *v, Result *res, Debug *dbg) {
    if (o->b8 != 0 && func_0041CB20(o, body, grip, v, res, dbg) != 1) return 0;
    if (o->bc != 0 && func_0041D140(o, body, grip, v, res, dbg) != 1) return 0;
    if (o->c0 != 0 && func_0041E678(o, body, grip, v, res, dbg) != 1) return 0;
    if (o->c4 != 0 && func_0041EFE0(o, body, grip, v, res, dbg) != 1) return 0;
    return 1;
}
}
