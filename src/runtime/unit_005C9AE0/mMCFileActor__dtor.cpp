/* compiler: ee-gcc2.96-no-strict-aliasing */
extern char mMCFileActor__vtable[], mActor__vtable[], D_00690CE0[];
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };


extern "C" void func_00105280(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void hObject__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


extern "C" void mMCFileActor__dtor(void *self, s32 deleteFlags) {
    *(char **)((char *)self+4) = mMCFileActor__vtable;
    func_00105280((char *)self + 0x40, 0x2);
    *(char **)((char *)self+4) = mActor__vtable;
    str_release((Str *)((char *)self + 0x10));
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x80, 0x4, D_00690CE0);
    }
}
