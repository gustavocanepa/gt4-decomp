/* Script-engine registration for MUpdateContext: sets its name through the vtable, links it to its parent class,
 * then registers 15 methods, 3 attributes (getter/setter), 1 class-level functions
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
extern "C" void func_002F3860(Obj *cls, Str *name, void (*getter)(void), void (*setter)(void));
extern "C" void func_003068A8(Obj *cls, Str *name, void (*function)(void));
extern "C" void MUpdateContext__get_cursor_speed_ratio(void);
extern "C" void MUpdateContext__get_repeat_start(void);
extern "C" void MUpdateContext__get_repeat_speed(void);
extern "C" void MUpdateContext__getPadButtonState(void);
extern "C" void MUpdateContext__getLastPadButtonState(void);
extern "C" void MUpdateContext__getPadAnalogChannel(void);
extern "C" void MUpdateContext__getLastPadAnalogChannel(void);
extern "C" void MUpdateContext__createRenderContext(void);
extern "C" void MUpdateContext__getRenderContext(void);
extern "C" void MUpdateContext__getStartPage(void);
extern "C" void MUpdateContext__setStartPage(void);
extern "C" void MUpdateContext__enterEventLoop(void);
extern "C" void MUpdateContext__leaveEventLoop(void);
extern "C" void MUpdateContext__loadGpb(void);
extern "C" void MUpdateContext__loadGpbFromMC(void);
extern "C" void MUpdateContext__existGpbBinary(void);
extern "C" void MUpdateContext__unloadGpb(void);
extern "C" void MUpdateContext__translate(void);
extern "C" void MUpdateContext__Sync(void);

extern "C" void mUpdateContext__registerNatives(Obj *cls) {
    Str name;
    {
        Str *namePtr = &name;
        const char *literal = "MUpdateContext";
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
            VEntry *thunk = (VEntry *)(cls->vtbl + 0x190);
            thunk->fn((char *)cls + thunk->delta, &name);
        }
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    adhoc__writeWordAt0x2C(cls, hObject__GetClassID());
    {
        Str *namePtr = &name;
        const char *literal = "cursor_speed_ratio";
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
        func_002F3860(cls, &name, MUpdateContext__get_cursor_speed_ratio, MUpdateContext__get_cursor_speed_ratio);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "repeat_start";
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
        func_002F3860(cls, &name, MUpdateContext__get_repeat_start, MUpdateContext__get_repeat_start);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "repeat_speed";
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
        func_002F3860(cls, &name, MUpdateContext__get_repeat_speed, MUpdateContext__get_repeat_speed);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getPadButtonState";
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
        func_002F3818(cls, &name, MUpdateContext__getPadButtonState);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getLastPadButtonState";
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
        func_002F3818(cls, &name, MUpdateContext__getLastPadButtonState);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getPadAnalogChannel";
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
        func_002F3818(cls, &name, MUpdateContext__getPadAnalogChannel);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getLastPadAnalogChannel";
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
        func_002F3818(cls, &name, MUpdateContext__getLastPadAnalogChannel);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "createRenderContext";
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
        func_002F3818(cls, &name, MUpdateContext__createRenderContext);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getRenderContext";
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
        func_002F3818(cls, &name, MUpdateContext__getRenderContext);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "getStartPage";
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
        func_002F3818(cls, &name, MUpdateContext__getStartPage);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "setStartPage";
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
        func_002F3818(cls, &name, MUpdateContext__setStartPage);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "enterEventLoop";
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
        func_002F3818(cls, &name, MUpdateContext__enterEventLoop);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "leaveEventLoop";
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
        func_002F3818(cls, &name, MUpdateContext__leaveEventLoop);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "loadGpb";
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
        func_002F3818(cls, &name, MUpdateContext__loadGpb);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "loadGpbFromMC";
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
        func_002F3818(cls, &name, MUpdateContext__loadGpbFromMC);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "existGpbBinary";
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
        func_002F3818(cls, &name, MUpdateContext__existGpbBinary);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "unloadGpb";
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
        func_002F3818(cls, &name, MUpdateContext__unloadGpb);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "translate";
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
        func_002F3818(cls, &name, MUpdateContext__translate);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *namePtr = &name;
        const char *literal = "Sync";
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
        func_003068A8(cls, &name, MUpdateContext__Sync);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
}
