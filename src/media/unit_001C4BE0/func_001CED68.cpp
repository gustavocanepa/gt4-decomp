/* compiler: ee-gcc2.96-nogcse */
typedef int s32;
struct Elem { char p[0x178]; };
/* func_001CEEC0 returns a one-word Result: tested through status(), the test
 * reads $v0 (the return register) while the copy for the field store lives in $a0. */
struct Result { s32 value; };
static inline s32 status(const Result *const x) { return x->value; }
extern char D_00688280[];
extern "C" void func_0043A408(void *, s32);
extern "C" void *func_0043DC20(void *);
extern "C" void func_00444210(void *, int);
struct Obj {
    void *vt; int pad; Elem arr[3]; char tail[0x50]; Result result;
    ~Obj() {
        vt = D_00688280;
        if (arr != 0) {
            Elem *e = arr + 3;
            if (arr != e) {
                do { e--; func_00444210(e, 2); } while (arr != e);
            }
        }
        func_0043A408(this, 0);
    }
};
extern "C" s32 func_00435768(void *, s32);
extern "C" s32 func_004354F8(void *, s32);
extern "C" Result func_001CEEC0(void *, void *, void *, Obj *, s32);
extern "C" void func_00435388(void *, s32, Obj *);

extern "C" s32 func_001CED68(void *a, void *b, void *c, s32 idx) {
    if (idx >= 0) {
        if (!func_00435768(c, idx) || func_004354F8(c, idx)) return 0;
    }
    Obj o;
    func_0043DC20(&o);
    o.result = func_001CEEC0(a, b, c, &o, idx);
    s32 r = status(&o.result);
    if (r != 0) return o.result.value;
    if (idx >= 0) func_00435388(c, idx, &o);
    return 0;
}
