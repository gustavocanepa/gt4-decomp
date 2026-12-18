/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
struct VE { s16 delta; s16 idx; void *fn; };
struct Rep { s32 len, cap, ref, sel; };
struct S00659988 { const char *name; };
struct H { char *p; s32 pad[3]; };
struct Q { char pad[0x10]; s32 f10; };
struct Ob { s32 pad0; char *vt; };
struct Data { Ob *f0; Ob *f4; };
extern char D_00690A30[];
extern "C" s32 mGarage__initHandleFromCast(void *) throw();
extern "C" void mGarageHandle__destroy(void *, s32) throw();
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" s32 func_00435780(s32, const char *, s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
#define VE_AT(o, off) ((VE *)((o)->vt + (off)))
extern "C" void MGarage__addCar(s32 *out, s32 a1, s32 mode, Data *d) {
    if (mode >= 2) {
        H h;
        mGarage__initHandleFromCast(&h);
        s32 s2 = ((Q *)h.p)->f10;
        mGarageHandle__destroy(&h, 2);
        VE *e1 = VE_AT(d->f4, 0x58);
        s32 r1 = ((s32 (*)(void *))e1->fn)((char *)d->f4 + e1->delta);
        VE *e3 = VE_AT(d->f0, 0x18);
        ((void (*)(H *, void *))e3->fn)(&h, (char *)d->f0 + e3->delta);
        const char *cs;
        Rep *r = (Rep *)h.p - 1;
        if (r->len == 0) {
            cs = D_00690A30;
        } else {
            h.p[r->len] = 0;
            cs = h.p;
        }
        s2 = func_00435780(s2, cs, r1, 0);
        Rep *q = (Rep *)h.p - 1;
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
        adhoc__boxInt(&h, s2);
        if (out != (s32 *)&h) {
            s32 nv = (s32)h.p;
            if (nv) RefCounter__retain(nv);
            if (*out) RefCounter__release(*out);
            *out = nv;
        }
        HInt__dtor(&h, 2);
    }
}
