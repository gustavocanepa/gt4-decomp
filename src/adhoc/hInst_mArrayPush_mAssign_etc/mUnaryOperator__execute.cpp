/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Thing { int x; };
struct H { Thing *p; int pad[3]; };
struct Stk { char pad[0x14]; s32 *arr; char pad2[8]; s32 count; };
struct Ctx { char pad[0x2C]; Stk *stk; };
typedef void (Thing::*PMF)(H *, s32 *, int, int);
struct Self { char pad[0xC]; PMF pmf; };
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

static inline s32 *pop(Stk *s) {
    s32 n = s->count - 1;
    s32 *a = s->arr;
    s->count = n;
    return a + n;
}

static inline Thing *deref(s32 *b) { return (Thing *)*b; }

extern "C" void mUnaryOperator__execute(Self *self, Ctx *c) {
    H h0;
    H *ph0 = &h0;
    s32 *b = pop(c->stk);
    RefHandle__initEmpty_0030BB18(ph0);
    (deref(b)->*(self->pmf))(&h0, b, 0, 0);
    Stk *s = c->stk;
    s32 *p = s->arr + s->count;
    if (p != (s32 *)&h0) {
        s32 newVal = *(s32 *)&h0;
        if (newVal != 0) RefCounter__retain(newVal);
        s32 oldVal = *p;
        if (oldVal != 0) RefCounter__release(oldVal);
        *p = newVal;
    }
    s->count = s->count + 1;
    RefHandle__destroy_00309378(&h0, 2);
}
