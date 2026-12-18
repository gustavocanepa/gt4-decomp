#include "types.h"

struct RefCounter;
struct S;

struct Obj {
    char pad0[4];
    char *vt;
};

struct VEntryB {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *, s32);
};

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hArray__allocateHandle_002EFBF0(void *arg0);
extern "C" s32 adhoc__readWordAt0x10_002FE250(S *arg0);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void func_002EEEB0(void *arg0, void *arg1, void *arg2);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void hArrayHandle__destroy(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void mNetConfHandle__destroy(void *arg0, s32 arg1);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetConf__GetIfcListEntry(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    Str t40;
    Str t50;
    Str t60;
    Str t70;
    s32 *p_s7;
    s32 *p_s6;
    void *p_s4;
    s32 newVal;
    s32 oldVal;

    if (arg2 > 0) {
        mNetConf__initHandleFromCast(buf0, arg1);
        p_s7 = buf1;
        hInt__initHandleFromCast(p_s7, arg3);
        p_s6 = buf2;
        hArray__allocateHandle_002EFBF0(p_s6);
        p_s4 = buf3;
        {
            void *self = (void *)p_s6[0];
            char *obj = (char *)buf0[0];
            Str *h = &t50;
            VEntryB *e = (VEntryB *)(((Obj *)obj)->vt + 0x2C0);
            s32 k0 = p_s7[0];
            obj = obj + e->delta;
            s32 t2 = adhoc__readWordAt0x10_002FE250((S *)k0);
            e->fn(h, obj, t2);
            hString__allocateHandle(&t40, h);
            func_002EEEB0(p_s4, self, &t40);
            RefHandle__destroy_00309378(p_s4, 2);
            hStringHandle__destroy(&t40, 2);
            str_release(h);
        }
        {
            void *self = (void *)p_s6[0];
            char *obj = (char *)buf0[0];
            Str *h = &t70;
            VEntryB *e = (VEntryB *)(((Obj *)obj)->vt + 0x2C8);
            s32 k0 = p_s7[0];
            obj = obj + e->delta;
            s32 t2 = adhoc__readWordAt0x10_002FE250((S *)k0);
            e->fn(h, obj, t2);
            hString__allocateHandle(&t60, h);
            func_002EEEB0(p_s4, self, &t60);
            RefHandle__destroy_00309378(p_s4, 2);
            hStringHandle__destroy(&t60, 2);
            str_release(h);
        }

        if (arg0 != p_s6) {
            newVal = *p_s6;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        hArrayHandle__destroy(p_s6, 2);
        HInt__dtor(p_s7, 2);
        mNetConfHandle__destroy(buf0, 2);
    }
}
