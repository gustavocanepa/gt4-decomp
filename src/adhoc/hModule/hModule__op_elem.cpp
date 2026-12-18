/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Handle { void *p; char pad[12]; };
struct Str { char *p; char pad[12]; };
struct Rep { int len, cap, ref, sel; };
struct Type { const char *name; };
struct Obj { int x; char *vt; };
struct E1 { short delta, index; void (*fn)(void *, void *); };
struct E2 { short delta, index; void (*fn)(void *, void *, void *); };
extern "C" void hModuleHandle__destroy(void *, int) throw();
extern "C" void hModule__initHandleFromCast(void *, void *) throw();
extern "C" void hModuleVariableHandle__destroy(void *, int);
extern "C" void func_00307D90(void *, void *, void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" int HSymID__GetID(void *);
extern "C" void RefHandle__destroy_00323B60(void *, int);
extern "C" void RefHandle__initEmpty_00323D08(void *);
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" Type *typeInfo__Char();
static inline void assign(Handle *dst, Handle *src) {
    if (dst != src) {
        void *p = src->p;
        if (p) RefCounter__retain(p);
        void *old = dst->p;
        if (old) RefCounter__release(old);
        dst->p = p;
    }
}
extern "C" void hModule__op_elem(void *unused, Handle *out, void *arg2, int n, Handle *args) {
    Handle h;
    if (n == 1) {
        Handle id;
        Handle v;
        Handle *pv;
        Handle *pi;
        hModule__initHandleFromCast(&h, arg2);
        {
            Str *ps = (Str *)&v;
            pi = &id;
            Obj *obj = (Obj *)args->p;
            E1 *e = (E1 *)(obj->vt + 0x18);
            e->fn(ps, (char *)obj + e->delta);
            pi->p = (void *)HSymID__GetID(ps);
            Rep *r = (Rep *)(ps->p - 16);
            if (--r->ref == 0) {
                int cap = r->cap + 16;
                adhoc__deallocateAligned(r, cap, 4, typeInfo__Char()->name);
            }
        }
        pv = &v;
        RefHandle__initEmpty_00323D08(pv);
        {
            Obj *obj = (Obj *)h.p;
            E2 *e = (E2 *)(obj->vt + 0x198);
            e->fn((char *)obj + e->delta, pv, pi);
        }
        if (pv->p == 0) {
            Handle temp;
            Handle *pt = &temp;
            RefHandle__initEmpty_0030BB18(pt);
            assign(out, pt);
            RefHandle__destroy_00309378(pt, 2);
        } else {
            Handle temp;
            Handle blank;
            Handle *pt;
            Handle *pb = &blank;
            RefHandle__initEmpty_0030BB18(pb);
            pt = &temp;
            func_00307D90(pt, pi, pb, pv);
            assign(out, pt);
            hModuleVariableHandle__destroy(pt, 2);
            RefHandle__destroy_00309378(pb, 2);
        }
        RefHandle__destroy_00323B60(pv, 2);
        hModuleHandle__destroy(&h, 2);
    } else {
        RefHandle__initEmpty_0030BB18(&h);
        assign(out, &h);
        RefHandle__destroy_00309378(&h, 2);
    }
}
