/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct VEnt { s16 delta; s16 pad; void (*fn)(void *, void *, void *, void *); };
struct VT { char pad[0xA8]; VEnt e; };
struct Obj { char pad[4]; VT *vt; };
struct T { Obj *o; char pad[0xC]; };
struct H { void *p; char pad[0xC]; };
struct Self { void *f0; };

extern char HSymbol__special_new_002F3AA0[];
extern char HSymbol__special_init_002F3AA0[];

extern "C" void hClassHandle__destroy(void *, int) throw();
extern "C" void hClass__initHandleFromCast(void *, void *) throw();
extern "C" void func_003069F8(void *, void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void func_0030B410(void *, void *, void *);
extern "C" void RefHandle__initEmpty_0030BB18(void *);

extern "C" void func_002F2ED8(Self *self, void *arg1, void *arg2, void *arg3) {
    H h;
    T t;
    hClass__initHandleFromCast(&h, arg1);
    T *pt = &t;
    RefHandle__initEmpty_0030BB18(pt);
    func_003069F8(h.p, pt, HSymbol__special_new_002F3AA0);
    if (pt->o != 0) {
        VEnt *e = &pt->o->vt->e;
        e->fn((char *)pt->o + e->delta, self, 0, arg1);
    }
    RefHandle__destroy_00309378(pt, 2);
    RefHandle__initEmpty_0030BB18(pt);
    func_0030B410(self->f0, pt, HSymbol__special_init_002F3AA0);
    if (pt->o != 0) {
        T u;
        T *pu = &u;
        RefHandle__initEmpty_0030BB18(pu);
        VEnt *e = &pt->o->vt->e;
        e->fn((char *)pt->o + e->delta, pu, arg2, arg3);
        RefHandle__destroy_00309378(pu, 2);
    }
    RefHandle__destroy_00309378(pt, 2);
    hClassHandle__destroy(&h, 2);
}
