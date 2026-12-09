/* compiler: ee-gcc2.96-nogcse */
/* NOT MATCHING: 1 of 86 instructions differ. Not part of the build. */
/*
 * Validates the index (func_00435768 / func_004354F8) when it is non-negative, builds a local
 * Obj (func_0043DC20, same layout and inline destructor as func_001CE578), runs func_001CEEC0
 * on it and, on success, func_00435388; the Obj destructor (vtable D_00688280, three 0x178-byte
 * elements destroyed in reverse with func_00444210(e, 2), base func_0043A408) runs on both exits.
 *
 * What decides the shape: the result is stored in a field of the object (o.result at 0x4C0):
 * that is retail's dead 'sw a0, 0x4C0(sp)' and the 0x500 frame, which a plain local cannot give;
 * the two index checks are one '||' condition (puts the early return-0 on the shared v0 = 0).
 *
 * Left (1 row): retail tests the call result in v0 ('beqz v0') after copying it to a0; here the
 * test uses the copy ('beqz a0'). Test spellings (!= 0, assignment in the condition, separate
 * local r, unsigned, goto) and profiles (only nogcse keeps the store) do not change it.
 */
typedef int s32;
struct Elem { char p[0x178]; };
extern char D_00688280[];
extern "C" void func_0043A408(void *, s32);
extern "C" void *func_0043DC20(void *);
extern "C" void func_00444210(void *, int);
struct Obj {
    void *vt; int pad; Elem arr[3]; char tail[0x50]; s32 result;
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
extern "C" s32 func_001CEEC0(void *, void *, void *, Obj *, s32);
extern "C" void func_00435388(void *, s32, Obj *);

extern "C" s32 func_001CED68(void *a, void *b, void *c, s32 idx) {
    if (idx >= 0) {
        if (!func_00435768(c, idx) || func_004354F8(c, idx)) return 0;
    }
    Obj o;
    func_0043DC20(&o);
    o.result = func_001CEEC0(a, b, c, &o, idx);
    if (o.result != 0) return o.result;
    if (idx >= 0) func_00435388(c, idx, &o);
    return 0;
}
