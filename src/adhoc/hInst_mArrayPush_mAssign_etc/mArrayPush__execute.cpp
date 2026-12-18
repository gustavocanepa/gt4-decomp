/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Obj;
struct VGet { short delta, index; void (*fn)(void *, s32, void *); };
struct Obj { s32 pad0; char *vt; };
struct Stk { char pad0[0x14]; Obj **arr; char pad1[8]; s32 top; };
struct A1 { char pad0[0x2C]; Stk *stk; };
struct A0 { char pad0[8]; s32 cnt; };

extern "C" void hArrayHandle__destroy(void *arg0, int arg1);
extern "C" void *hArray__allocateHandle_002EFC48(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

extern "C" void mArrayPush__execute(A0 *arg0, A1 *arg1) {
    Obj *h;
    s32 i = 0;
    Stk *st;
    Obj **d;

    hArray__allocateHandle_002EFC48(&h, arg0->cnt);
    if (arg0->cnt > 0) {
        Obj *o = h;
        do {
            Stk *t = arg1->stk;
            VGet *g = (VGet *)(o->vt + 0x78);
            void *adjusted = (char *)o + g->delta;
            t->top = t->top - 1;
            g->fn(adjusted, arg0->cnt - i - 1, t->arr + t->top);
            i++;
            o = h;
        } while (i < arg0->cnt);
    }
    st = arg1->stk;
    d = st->arr + st->top;
    if (d != &h) {
        Obj *p = h;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*d != 0) {
            RefCounter__release(*d);
        }
        *d = p;
    }
    st->top = st->top + 1;
    hArrayHandle__destroy(&h, 2);
}
