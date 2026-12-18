/* compiler: ee-gcc2.96-no-strict-aliasing */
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

struct Self {
    char pad0[8];
    Str s;
};

extern "C" char *func_005C2560(Rep *r);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void func_002B71D0(void *a, void *b) throw();
extern "C" void func_002B7310(void *a, void *b) throw();

extern "C" void mLocalizedText__virtual_08(Self *self, Self *src_) {
    Str tmp[4];
    Str *dst = &self->s;
    Str *src = &src_->s;
    if (src != dst) {
        {
            Rep *q = (Rep *)(*(s32 *)&dst->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            s32 p = *(s32 *)&src->p;
            Rep *r = (Rep *)(p - 0x10);
            s32 d = p;
            if (r->sel != 0) {
                d = (s32)func_005C2560(r);
            } else {
                r->ref++;
            }
            *(s32 *)&dst->p = d;
        }
    }
    func_002B71D0(tmp, src_);
    func_002B7310(self, tmp);
    {
        Rep *q = (Rep *)(*(s32 *)&tmp[0].p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
}
