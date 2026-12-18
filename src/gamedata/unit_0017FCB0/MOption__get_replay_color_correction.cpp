struct VEntry { short delta, index; int (*fn)(void *); };
struct Value { int first; VEntry *vt; };
struct Vec4 { int x,y,z,w; };
struct Data { char pad[0x1194]; Vec4 v; };
struct Input { char pad[0x10]; Data *data; };
struct Handle { void *p; char pad[12]; };
extern "C" void mOptionHandle__destroy(Handle *, int) throw();
extern "C" void mOption__initHandleFromCast(Handle *, void *) throw();
extern "C" void hArrayHandle__destroy(Handle *, int);
extern "C" void hArray__initHandleFromCast(Handle *, void *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void hArray__allocateHandle_002EFBF0(Handle *);
extern "C" Value **HArray__operator_index(Handle *, int);
extern "C" void HInt__dtor(Handle *, int);
extern "C" void adhoc__boxInt(Handle *, int);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
static inline int get(Handle *h, int i) {
    Value *p = *HArray__operator_index(h, i);
    VEntry *v = &p->vt[11];
    return v->fn((char *)p + v->delta);
}
static inline void store(Handle *p, const Vec4 *v) {
    ((Input *)p->p)->data->v = *v;
    mOptionHandle__destroy(p, 2);
}
extern "C" void MOption__get_replay_color_correction(void **ret, void *input, int n, void *arg) {
    union { Vec4 v; Handle h; } a;
    Handle b,c,d,e,f,g,h;
    if (n > 0) {
        hArray__initHandleFromCast(&b, arg);
        a.v.x = get(&b, 0);
        a.v.y = get(&b, 1);
        a.v.z = get(&b, 2);
        a.v.w = get(&b, 3);
        mOption__initHandleFromCast(&c, input);
        store(&c, &a.v);
        hArrayHandle__destroy(&b, 2);
        return;
    }
    mOption__initHandleFromCast(&a.h, input);
    Data *data = ((Input *)a.h.p)->data;
    mOptionHandle__destroy(&a.h, 2);
    hArray__allocateHandle_002EFBF0(&a.h);
    Vec4 *v = &data->v;
    Handle *dest = &d;
    { void *p = a.h.p;
    adhoc__boxInt(&e, v->x);
    func_002EEEB0(dest, p, &e);
    RefHandle__destroy_00309378(dest, 2);
    HInt__dtor(&e, 2);
    }
    { void *p = a.h.p;
    adhoc__boxInt(&f, v->y);
    func_002EEEB0(dest, p, &f);
    RefHandle__destroy_00309378(dest, 2);
    HInt__dtor(&f, 2);
    }
    { void *p = a.h.p;
    adhoc__boxInt(&g, v->z);
    func_002EEEB0(dest, p, &g);
    RefHandle__destroy_00309378(dest, 2);
    HInt__dtor(&g, 2);
    }
    { void *p = a.h.p;
    adhoc__boxInt(&h, v->w);
    func_002EEEB0(dest, p, &h);
    RefHandle__destroy_00309378(dest, 2);
    HInt__dtor(&h, 2);
    }
    if (ret != &a.h.p) {
        void *p = a.h.p;
        if (p) RefCounter__retain(p);
        if (*ret) RefCounter__release(*ret);
        *ret = p;
    }
    hArrayHandle__destroy(&a.h, 2);
}
