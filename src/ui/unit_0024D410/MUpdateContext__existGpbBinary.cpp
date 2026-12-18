/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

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

struct Handle {
    s32 p;
    char pad[0xC];
};

struct VEntry18 {
    s16 delta;
    s16 index;
    Str (*fn)(void *);
};

struct VEntry1D0 {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, Str *);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

extern "C" void mUpdateContextHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mUpdateContext__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" struct S00659988 *typeInfo__Char(void);

extern "C" void MUpdateContext__existGpbBinary(s32 *arg0, void *arg1, s32 arg2, VObj **arg3) {
    Handle h;
    Handle a;
    if (arg2 > 0) {
        Handle *pa = &a;
        mUpdateContext__initHandleFromCast(pa, arg1);
        {
            VObj *self = (VObj *)pa->p;
            VEntry1D0 *e = (VEntry1D0 *)(self->vtbl + 0x1D0);
            void *adj = (char *)self + e->delta;
            VObj *o = *arg3;
            VEntry18 *e2 = (VEntry18 *)(o->vtbl + 0x18);
            Str s = e2->fn((char *)o + e2->delta);
            Str *ps = &s;
            s32 r = e->fn(adj, ps);
            adhoc__boxInt(&h, r != 0);
            if ((void *)arg0 != (void *)&h) {
                s32 newVal = h.p;
                s32 oldVal;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            HInt__dtor(&h, 2);
            {
                Rep *q = (Rep *)(ps->p - 0x10);
                if (--q->ref == 0) {
                    s32 size = q->cap + 0x10;
                    adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
                }
            }
        }
        mUpdateContextHandle__destroy(pa, 2);
    }
}
