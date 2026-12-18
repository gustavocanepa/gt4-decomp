/* Script-engine registration for MRenderContext: sets its name through the vtable, links it to its parent class,
 * then registers 24 methods, 13 attributes (getter/setter)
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
extern "C" void MRenderContext__startPage(void);
extern "C" void MRenderContext__closePage(void);
extern "C" void MRenderContext__getCurrentPage(void);
extern "C" void MRenderContext__pushPage(void);
extern "C" void MRenderContext__finish(void);
extern "C" void MRenderContext__loadGpb(void);
extern "C" void MRenderContext__unloadGpb(void);
extern "C" void MRenderContext__existGpbBinary(void);
extern "C" void MRenderContext__sync(void);
extern "C" void MRenderContext__pushEvent(void);
extern "C" void MRenderContext__flushKeyEvent(void);
extern "C" void MRenderContext__filterEvent(void);
extern "C" void MRenderContext__flushEvent(void);
extern "C" void MRenderContext__captureScreen(void);
extern "C" void MRenderContext__releaseScreen(void);
extern "C" void MRenderContext__shotScreen(void);
extern "C" void MRenderContext__getUpdateContext(void);
extern "C" void MRenderContext__translate(void);
extern "C" void MRenderContext__getCommonPage(void);
extern "C" void MRenderContext__openOSKeyboard(void);
extern "C" void MRenderContext__closeOSKeyboard(void);
extern "C" void MRenderContext__getCursorProject(void);
extern "C" void MRenderContext__getPrelightWidget(void);
extern "C" void MRenderContext__setMousePositionOnFocus(void);
extern "C" void MRenderContext__get_enable(void);
extern "C" void MRenderContext__get_event_mask(void);
extern "C" void MRenderContext__get_clear(void);
extern "C" void MRenderContext__get_pause(void);
extern "C" void MRenderContext__get_transition(void);
extern "C" void MRenderContext__get_time_after_last_input(void);
extern "C" void MRenderContext__get_opacity(void);
extern "C" void MRenderContext__get_cursor(void);
extern "C" void MRenderContext__get_cursor_visible(void);
extern "C" void MRenderContext__get_cursor_speed_ratio(void);
extern "C" void MRenderContext__get_follow_mode(void);
extern "C" void MRenderContext__get_grab_widget(void);
extern "C" void MRenderContext__set_popup_widget(void);

extern "C" void mRenderContext__registerNatives(Obj *cls) {
    Str name;
    {
        Str *namePtr = &name;
        const char *literal = "MRenderContext";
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
        const char *literal = "startPage";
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
        func_002F3818(cls, &name, MRenderContext__startPage);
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
        const char *literal = "closePage";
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
        func_002F3818(cls, &name, MRenderContext__closePage);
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
        const char *literal = "getCurrentPage";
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
        func_002F3818(cls, &name, MRenderContext__getCurrentPage);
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
        const char *literal = "pushPage";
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
        func_002F3818(cls, &name, MRenderContext__pushPage);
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
        const char *literal = "finish";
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
        func_002F3818(cls, &name, MRenderContext__finish);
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
        func_002F3818(cls, &name, MRenderContext__loadGpb);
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
        func_002F3818(cls, &name, MRenderContext__unloadGpb);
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
        func_002F3818(cls, &name, MRenderContext__existGpbBinary);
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
        const char *literal = "sync";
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
        func_002F3818(cls, &name, MRenderContext__sync);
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
        const char *literal = "pushEvent";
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
        func_002F3818(cls, &name, MRenderContext__pushEvent);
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
        const char *literal = "flushKeyEvent";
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
        func_002F3818(cls, &name, MRenderContext__flushKeyEvent);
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
        const char *literal = "filterEvent";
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
        func_002F3818(cls, &name, MRenderContext__filterEvent);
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
        const char *literal = "flushEvent";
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
        func_002F3818(cls, &name, MRenderContext__flushEvent);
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
        const char *literal = "captureScreen";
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
        func_002F3818(cls, &name, MRenderContext__captureScreen);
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
        const char *literal = "releaseScreen";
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
        func_002F3818(cls, &name, MRenderContext__releaseScreen);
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
        const char *literal = "shotScreen";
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
        func_002F3818(cls, &name, MRenderContext__shotScreen);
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
        const char *literal = "getUpdateContext";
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
        func_002F3818(cls, &name, MRenderContext__getUpdateContext);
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
        func_002F3818(cls, &name, MRenderContext__translate);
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
        const char *literal = "getCommonPage";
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
        func_002F3818(cls, &name, MRenderContext__getCommonPage);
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
        const char *literal = "openOSKeyboard";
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
        func_002F3818(cls, &name, MRenderContext__openOSKeyboard);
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
        const char *literal = "closeOSKeyboard";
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
        func_002F3818(cls, &name, MRenderContext__closeOSKeyboard);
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
        const char *literal = "getCursorProject";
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
        func_002F3818(cls, &name, MRenderContext__getCursorProject);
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
        const char *literal = "getPrelightWidget";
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
        func_002F3818(cls, &name, MRenderContext__getPrelightWidget);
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
        const char *literal = "setMousePositionOnFocus";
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
        func_002F3818(cls, &name, MRenderContext__setMousePositionOnFocus);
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
        const char *literal = "enable";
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
        func_002F3860(cls, &name, MRenderContext__get_enable, MRenderContext__get_enable);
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
        const char *literal = "event_mask";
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
        func_002F3860(cls, &name, MRenderContext__get_event_mask, MRenderContext__get_event_mask);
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
        const char *literal = "clear";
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
        func_002F3860(cls, &name, MRenderContext__get_clear, MRenderContext__get_clear);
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
        const char *literal = "pause";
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
        func_002F3860(cls, &name, MRenderContext__get_pause, MRenderContext__get_pause);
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
        const char *literal = "transition";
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
        func_002F3860(cls, &name, MRenderContext__get_transition, MRenderContext__get_transition);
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
        const char *literal = "time_after_last_input";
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
        func_002F3860(cls, &name, MRenderContext__get_time_after_last_input, MRenderContext__get_time_after_last_input);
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
        const char *literal = "opacity";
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
        func_002F3860(cls, &name, MRenderContext__get_opacity, MRenderContext__get_opacity);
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
        const char *literal = "cursor";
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
        func_002F3860(cls, &name, MRenderContext__get_cursor, MRenderContext__get_cursor);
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
        const char *literal = "cursor_visible";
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
        func_002F3860(cls, &name, MRenderContext__get_cursor_visible, MRenderContext__get_cursor_visible);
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
        func_002F3860(cls, &name, MRenderContext__get_cursor_speed_ratio, MRenderContext__get_cursor_speed_ratio);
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
        const char *literal = "follow_mode";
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
        func_002F3860(cls, &name, MRenderContext__get_follow_mode, MRenderContext__get_follow_mode);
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
        const char *literal = "grab_widget";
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
        func_002F3860(cls, &name, MRenderContext__get_grab_widget, MRenderContext__get_grab_widget);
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
        const char *literal = "popup_widget";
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
        func_002F3860(cls, &name, 0, MRenderContext__set_popup_widget);
        {
            Rep *rep = (Rep *)(name.p - 0x10);
            if (--rep->ref == 0) {
                s32 blockSize = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, blockSize, 4, typeInfo__Char()->name);
            }
        }
    }
}
