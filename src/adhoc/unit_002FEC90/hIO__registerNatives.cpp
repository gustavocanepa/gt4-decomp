/* Script-engine registration for IO: sets its name through the vtable, links it to its parent class hObject (class id from hObject__GetClassID),
 * then registers 2 methods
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
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
struct HInt { s32 v[4]; HInt(s32 x) { adhoc__boxInt(this, x); } ~HInt() { HInt__dtor(this, 2); } };
extern "C" void func_00306938(Obj *arg0, Str *arg1, const HInt &arg2);
extern char D_0069DA20[];
extern char D_0069DA28[];
extern char D_0069DA30[];
extern char D_0069DA38[];
extern char D_0069DA40[];
extern char D_0069DA48[];
extern "C" void IO__read(void);
extern "C" void IO__write(void);

extern "C" void hIO__registerNatives(Obj *cls) {
    Str name;
    {
        Str *namePtr = &name;
        const char *literal = D_0069DA20;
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
    {
        Str *namePtr = &name;
        const char *literal = D_0069DA28;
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
        func_00306938(cls, &name, HInt(1));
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
        const char *literal = D_0069DA30;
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
        func_00306938(cls, &name, HInt(2));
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
        const char *literal = D_0069DA38;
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
        func_00306938(cls, &name, HInt(8));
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
        const char *literal = D_0069DA40;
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
        func_002F3818(cls, &name, IO__read);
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
        const char *literal = D_0069DA48;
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
        func_002F3818(cls, &name, IO__write);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
}
