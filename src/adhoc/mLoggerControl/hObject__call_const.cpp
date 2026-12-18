/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Obj;
struct Handle { Obj *p; s32 pad[3]; };
struct Store { char pad0[0x14]; Obj **data; char pad18[8]; s32 count; };
struct State { char pad0[0x2C]; Store *store; };
extern char HSymbol__OP_CALL[];
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void hObject__send(void *, void *, const void *, s32, const void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void RefHandle__destroy_00309378(void *, s32) throw();
extern "C" void hObject__call_const(void *self, State **arg1, s32 arg2, const void *arg3) {
    Handle h;
    RefHandle__initEmpty_0030BB18(&h);
    hObject__send(self, &h, HSymbol__OP_CALL, arg2, arg3);
    Store *s = (*arg1)->store;
    Obj **dst = s->data + s->count;
    if (dst != (Obj **)&h) {
        Obj *p = h.p;
        if (p) RefCounter__retain(p);
        if (*dst) RefCounter__release(*dst);
        *dst = p;
    }
    s->count++;
    RefHandle__destroy_00309378(&h, 2);
}
