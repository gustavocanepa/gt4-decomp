/* Script-engine registration for MRunViewer: sets its name through the vtable, links it to its parent class hObject (class id from hObject__GetClassID),
 * then registers 17 methods, 2 static functions (inferred from knowledge/script-engine.md, section 3.3), 1 registration on a global symbol object
 * so scripts can call into C++ (see knowledge/script-engine.md, section 3.3).
 * Each registration builds the member name as a refcounted string from a literal and releases it afterwards;
 * the repeated inline blocks are the compiler expansion of that string constructor/destructor and are kept as is. */
#define GT4_DECLS
#include "gt4/hObject.h"
typedef int s32;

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
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, Str *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern Rep D_00659FA8;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void adhoc__writeWordAt0x2C(Obj *cls, s32 parentClassId);
extern "C" void func_002F3818(Obj *cls, Str *name, void (*method)(void));
extern "C" void func_00306780(Obj *cls, void *symbol, void (*function)(void));
extern "C" void func_003068A8(Obj *cls, Str *name, void (*function)(void));
extern char D_00692C10[];
extern char D_00692C20[];
extern char D_00692C30[];
extern char D_00692C40[];
extern char D_00692C58[];
extern char D_00692C70[];
extern char D_00692C80[];
extern char D_00692C90[];
extern char D_00692CA0[];
extern char D_00692CB0[];
extern char D_00692CC0[];
extern char D_00692CD0[];
extern char D_00692CE0[];
extern char D_00692CF0[];
extern char D_00692D00[];
extern char D_00692D10[];
extern char D_00692D20[];
extern char D_00692D30[];
extern char D_00692D40[];
extern char D_00692D58[];
extern char HSymbol__special_new_001A9930[];
extern "C" void MRunViewer__script_new(void);
extern "C" void MRunViewer__getEntryCarCode(void);
extern "C" void MRunViewer__setEntryCarCode(void);
extern "C" void MRunViewer__getEntryCarColorIndex(void);
extern "C" void MRunViewer__setEntryCarColorIndex(void);
extern "C" void MRunViewer__getMessage(void);
extern "C" void MRunViewer__setMessage(void);
extern "C" void MRunViewer__getRaceType(void);
extern "C" void MRunViewer__setRaceType(void);
extern "C" void MRunViewer__getRunMode(void);
extern "C" void MRunViewer__setRunMode(void);
extern "C" void MRunViewer__getCapturePath(void);
extern "C" void MRunViewer__setCapturePath(void);
extern "C" void MRunViewer__getRenderPath(void);
extern "C" void MRunViewer__setRenderPath(void);
extern "C" void MRunViewer__getOptionPath(void);
extern "C" void MRunViewer__setOptionPath(void);
extern "C" void MRunViewer__getMaxEntryCars(void);
extern "C" void MRunViewer__getRaceDebugFlag(void);
extern "C" void MRunViewer__setRaceDebugFlag(void);

extern "C" void mRunViewer__registerNatives(Obj *cls) {
    Str name;
    {
        Str *namePtr = &name;
        const char *literal = D_00692C10;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        {
            VEntry *entry = (VEntry *)(cls->vtbl + 0x190);
            entry->fn((char *)cls + entry->delta, &name);
        }
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    adhoc__writeWordAt0x2C(cls, hObject__GetClassID());
    func_00306780(cls, HSymbol__special_new_001A9930, MRunViewer__script_new);
    {
        Str *namePtr = &name;
        const char *literal = D_00692C20;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getEntryCarCode);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C30;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setEntryCarCode);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C40;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getEntryCarColorIndex);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C58;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setEntryCarColorIndex);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C70;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getMessage);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C80;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setMessage);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692C90;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getRaceType);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CA0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setRaceType);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CB0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getRunMode);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CC0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setRunMode);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CD0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getCapturePath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CE0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setCapturePath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692CF0;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getRenderPath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D00;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setRenderPath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D10;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getOptionPath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D20;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__setOptionPath);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D30;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_002F3818(cls, &name, MRunViewer__getMaxEntryCars);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D40;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_003068A8(cls, &name, MRunViewer__getRaceDebugFlag);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = D_00692D58;
        Rep *emptyRep = &D_00659FA8;
        char *chars;
        if (emptyRep->sel != 0) {
            chars = func_005C2560(emptyRep);
        } else {
            chars = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        namePtr->p = chars;
        func_005C2630(namePtr, 0, -1, literal, func_0057F260(literal));
        func_003068A8(cls, &name, MRunViewer__setRaceDebugFlag);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
}
