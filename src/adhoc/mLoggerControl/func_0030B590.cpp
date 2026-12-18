/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Obj;
struct Array { s32 x; Obj **data; };
struct Obj { s32 x; char *vt; s32 y; Array *arr; };
struct Handle { Obj *p; s32 pad[3]; };
struct VGet { short delta, index; s32 (*fn)(void *); };
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefHandle__destroy_00309378(void *, s32) throw();
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void func_0030B590(Obj *self, Obj **dst, s32 index) {
    Obj *p;
    if (self->arr) {
        VGet *e = (VGet *)(self->vt + 0x50);
        e->fn((char *)self + e->delta);
        Obj **src = self->arr->data + index;
        if (dst != src) {
            p = *src;
            if (p) RefCounter__retain(p);
            if (*dst) RefCounter__release(*dst);
            *dst = p;
        }
    } else {
        Handle h;
        RefHandle__initEmpty_0030BB18(&h);
        if (dst != (Obj **)&h) {
            p = h.p;
            if (p) RefCounter__retain(p);
            if (*dst) RefCounter__release(*dst);
            *dst = p;
        }
        RefHandle__destroy_00309378(&h, 2);
    }
}
