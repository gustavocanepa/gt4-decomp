/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
struct VE { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VO { char pad[4]; VE *vtbl; };
struct Thing { int x; };
struct H { Thing *p; int pad[3]; };
struct Stk { char pad[0x14]; s32 *arr; char pad2[8]; s32 count; };
struct Ctx { char pad[0x2C]; Stk *stk; };
typedef void (Thing::*PMF)(H *, H *, int, void *);
struct Self { char pad[0xC]; PMF pmf; };
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

static inline s32 *pop(Stk *s) {
    return s->arr + --s->count;
}

static inline void vcall(char *o, int off, void *arg) {
    VE *e = (VE *)((char *)((VO *)o)->vtbl + off);
    e->fn(o + e->delta, arg);
}

static inline Thing *deref(H *h) { return h->p; }

static inline void assign(s32 *p, H *src) {
    if (p != (s32 *)src) {
        s32 newVal = *(s32 *)src;
        if (newVal != 0) RefCounter__retain(newVal);
        s32 oldVal = *p;
        if (oldVal != 0) RefCounter__release(oldVal);
        *p = newVal;
    }
}

extern "C" void mBinaryAssignOperator__execute(Self *self, Ctx *c) {
    H h0;
    H h1;
    s32 *a = pop(c->stk);
    s32 *b = pop(c->stk);
    RefHandle__initEmpty_0030BB18(&h0);
    vcall((char *)*b, 0x88, &h0);
    RefHandle__initEmpty_0030BB18(&h1);
    (deref(&h0)->*(self->pmf))(&h1, &h0, 1, a);
    vcall((char *)*b, 0x90, &h1);
    Stk *s = c->stk;
    s32 *p = s->arr + s->count;
    assign(p, &h1);
    s->count = s->count + 1;
    RefHandle__destroy_00309378(&h1, 2);
    RefHandle__destroy_00309378(&h0, 2);
}
