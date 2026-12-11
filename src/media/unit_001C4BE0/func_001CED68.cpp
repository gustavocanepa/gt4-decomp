/* compiler: ee-gcc2.96-nogcse */
/*
 * Validate the requested index, prepare the temporary equipment object,
 * and load its data. Propagate a nonzero file result before updating
 * the indexed equipment on success.
 *
 * The one-word Result and its status accessor follow the matched
 * same-unit convention in func_001CDE38. Keep the Result separate
 * from Obj: the latter has the layout used in func_001CE578.
 */
typedef int s32;
struct Result { int value; };
static inline int status(const Result *const x) { return x->value; }
struct Elem { char p[0x178]; };
extern char D_00688280[];
extern "C" void func_0043A408(void *, s32);
extern "C" void *func_0043DC20(void *);
extern "C" void SPEC_DATABASE__CarEquipments__setVariationOrder(void *, int);
struct Obj {
    void *vt;
    int pad;
    Elem arr[3];
    char tail[0x50];
    ~Obj() {
        vt = D_00688280;
        if (arr != 0) {
            Elem *e = arr + 3;
            if (arr != e) {
                do { e--; SPEC_DATABASE__CarEquipments__setVariationOrder(e, 2); } while (arr != e);
            }
        }
        func_0043A408(this, 0);
    }
};
extern "C" s32 func_00435768(void *, s32);
extern "C" s32 func_004354F8(void *, s32);
extern "C" Result func_001CEEC0(void *, void *, void *, void *, int);
extern "C" void func_00435388(void *, s32, Obj *);

extern "C" s32 func_001CED68(void *a, void *b, void *c, s32 idx) {
    if (idx >= 0) {
        if (!func_00435768(c, idx) || func_004354F8(c, idx)) return 0;
    }
    Obj o;
    func_0043DC20(&o);
    Result result = func_001CEEC0(a, b, c, &o, idx);
    if (status(&result)) return result.value;
    if (idx >= 0) func_00435388(c, idx, &o);
    return 0;
}
