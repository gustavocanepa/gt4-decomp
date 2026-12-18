/* Script-engine registration for MCrossTransition: sets its name through the vtable, links it to its parent class mTransition (class id from mTransition__GetClassID),
 * then registers 5 attributes (getter/setter), 2 registrations on a global symbol object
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
extern "C" int mTransition__GetClassID(void);
extern "C" void func_002F36E0(Obj *cls, void *symbol, void (*method)(void));
extern "C" void func_002F3860(Obj *cls, Str *name, void (*getter)(void), void (*setter)(void));
extern "C" void func_00306780(Obj *cls, void *symbol, void (*function)(void));
extern char D_0069AEA8[];
extern char D_0069AEC0[];
extern char D_0069AEC8[];
extern char D_0069AED0[];
extern char D_0069AEE0[];
extern char D_0069AEF0[];
extern char HSymbol__special_new_0028A990[];
extern char HSymbol__special_init_0028A990[];
extern "C" void MCrossTransition__script_new(void);
extern "C" void MCrossTransition__script_init(void);
extern "C" void MCrossTransition__get_type(void);
extern "C" void MCrossTransition__get_period(void);
extern "C" void MCrossTransition__get_magnify_ratio(void);
extern "C" void MCrossTransition__get_magnify_diff(void);
extern "C" void MCrossTransition__get_with_black(void);

extern "C" void mCrossTransition__InitClass(Obj *cls) {
    Str name;
    {
        Str *namePtr = &name;
        const char *literal = D_0069AEA8;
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
    adhoc__writeWordAt0x2C(cls, mTransition__GetClassID());
    func_00306780(cls, HSymbol__special_new_0028A990, MCrossTransition__script_new);
    func_002F36E0(cls, HSymbol__special_init_0028A990, MCrossTransition__script_init);
    {
        Str *namePtr = &name;
        const char *literal = D_0069AEC0;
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
        func_002F3860(cls, &name, MCrossTransition__get_type, MCrossTransition__get_type);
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
        const char *literal = D_0069AEC8;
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
        func_002F3860(cls, &name, MCrossTransition__get_period, MCrossTransition__get_period);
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
        const char *literal = D_0069AED0;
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
        func_002F3860(cls, &name, MCrossTransition__get_magnify_ratio, MCrossTransition__get_magnify_ratio);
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
        const char *literal = D_0069AEE0;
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
        func_002F3860(cls, &name, MCrossTransition__get_magnify_diff, MCrossTransition__get_magnify_diff);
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
        const char *literal = D_0069AEF0;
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
        func_002F3860(cls, &name, MCrossTransition__get_with_black, MCrossTransition__get_with_black);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 capacity = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, capacity, 4, typeInfo__Char()->name);
            }
        }
    }
}
