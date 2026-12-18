/* Creates a mUpdateContextPS2 object (0x434 bytes), wraps it in a handle (mUpdateContextHandle__initRetained), stores the handle into the field at +0x20 of self with the usual retain/release pair, writes arg1 into the new object's +0xD4 and passes the handle and the data at +0x24 of self to func_00306638. Purpose of the +0xD4 value unknown; the object-creation recipe is inferred from the structor name. */
#include "types.h"

struct Obj1 { char pad[0xD4]; s32 fD4; };
struct Self { char pad[0x20]; Obj1 *f20; char pad24[4]; };
struct H { s32 v; char pad[0xC]; };

extern "C" void *adhoc__allocateAligned(u32, int, const char *);
extern "C" void mUpdateContextPS2__structor_0(void *) throw();
extern "C" s32 mUpdateContextHandle__initRetained(void *, void *);
extern "C" void mUpdateContextHandle__destroy(void *, int);
extern "C" void RefHandle__destroy_002EA590(void *, int);
extern "C" s32 adhoc__adjustArg1By0x38ToRefHandle_copyRetained(void *, s32);
extern "C" void func_002ECDE0(void *);
extern "C" void hModuleHandle__destroy(void *, int);
extern "C" void *func_00306638(void *, s32, void *);
extern "C" void RefHandle__destroy_00323B60(void *, int);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern char D_00697970[];

extern "C" void func_00219570(Self *self, s32 value) {
    H resolved;
    H scratch;
    H created;
    s32 *handlePtr = &created.v;
    void *context = adhoc__allocateAligned(0x434, 4, D_00697970);
    mUpdateContextPS2__structor_0(context);
    *(void **)&created = context;
    mUpdateContextHandle__initRetained(&resolved, handlePtr);
    handlePtr = (s32 *)&self->f20;
    if (handlePtr != &resolved.v) {
        s32 newHandle = resolved.v;
        if (newHandle != 0) RefCounter__retain(newHandle);
        if (*handlePtr != 0) RefCounter__release(*handlePtr);
        *handlePtr = newHandle;
    }
    mUpdateContextHandle__destroy(&resolved, 2);
    H *scratchPtr = &scratch;
    ((Obj1 *)*handlePtr)->fD4 = value;
    func_002ECDE0(scratchPtr);
    adhoc__adjustArg1By0x38ToRefHandle_copyRetained(&resolved, scratchPtr->v);
    RefHandle__destroy_002EA590(scratchPtr, 2);
    func_00306638(scratchPtr, resolved.v, (char *)self + 0x24);
    RefHandle__destroy_00323B60(scratchPtr, 2);
    hModuleHandle__destroy(&resolved, 2);
}
