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

struct VEnt {
    short adj;
    short pad;
    s32 (*fn)(void *);
};

struct VTab {
    char pad[0x1A0];
    VEnt e;
};

struct Strm {
    s32 pad0;
    VTab *vt;
};

struct Self {
    Str s;
    s32 flag;
    Strm *strm;
};

extern "C" char *func_005C2560(Rep *r);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" int func_002F70A0(void *, void *, int);

extern "C" s32 func_0020E538(Self *self, Str *src, s32 arg) {
    Str *dst = &self->s;
    Strm **ps = &self->strm;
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
    self->flag = 1;
    func_002F70A0(*ps, src, arg);
    Strm *m = *ps;
    VEnt *e = &m->vt->e;
    return e->fn((char *)m + e->adj) == 0;
}
