/* Purpose unknown. It is not a registration function although it sits in the script-registration unit: it creates a handle
 * object (hArray__allocateHandle_002EFBF0), builds a 16-byte object from the float argument (adhoc__boxFloat / func_002EEEB0), builds a refcounted
 * string from the literal at D_00692250 and passes it, with the three object arguments, to func_0023A538 and func_00250CE0,
 * then destroys everything. The inline string block is the compiler expansion of the string constructor/destructor. */
#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct Obj16 {
    char pad[0x10];
};

extern Rep D_00659FA8;
extern char D_00692250[];

extern "C" void mScriptEventHandle__destroy(void *, int);
extern "C" void func_0023A538(void *, void *, void *, void *, void *);
extern "C" void func_00250CE0(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *func_002EEEB0(void *, void *, void *);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" void adhoc__boxFloat(void *, float);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_0057F260(const char *);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(void *);
extern "C" void *func_005C2630(void *, u32, u32, const char *, u32);

extern "C" void func_00193FC8(void *first, void *second, void *third, float amount) {
    struct { void *p; char pad[0xC]; } handle;
    Obj16 result;
    Obj16 temp;
    Str text;
    const char *literal;
    Obj16 *resultPtr;
    hArray__allocateHandle_002EFBF0(&handle);
    resultPtr = &result;
    {
        Obj16 *tempPtr = &temp;
        void *handleObj = handle.p;
        adhoc__boxFloat(tempPtr, amount);
        func_002EEEB0(resultPtr, handleObj, tempPtr);
        RefHandle__destroy_00309378(resultPtr, 2);
        HFloat__dtor(tempPtr, 2);
    }
    {
        Str *textPtr = &text;
        literal = D_00692250;
        {
            Rep *emptyRep = &D_00659FA8;
            char *chars = (char *)(emptyRep + 1);
            if (emptyRep->sel != 0) {
                chars = func_005C2560(emptyRep);
            } else {
                emptyRep->ref++;
            }
            textPtr->p = chars;
        }
        func_005C2630(textPtr, 0, -1, literal, func_0057F260(literal));
        func_0023A538(resultPtr, third, first, textPtr, &handle);
        func_00250CE0(second, resultPtr);
        mScriptEventHandle__destroy(resultPtr, 2);
        {
            Rep *rep = (Rep *)(textPtr->p - 0x10);
            if (--rep->ref == 0) {
                s32 bytes = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, bytes, 4, typeInfo__Char()->name);
            }
        }
    }
    hArrayHandle__destroy(&handle, 2);
}
