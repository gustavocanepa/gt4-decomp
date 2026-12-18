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

struct SS {
    char *p;
    s32 pad[3];
};

struct Str {
    char *p;
};

struct Val {
    char pad0[4];
    char *vtbl;
};

struct SV {
    char pad0[0x14];
    Val *val;
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, void *);
};

extern char D_0069DAF0[];
extern char D_0069DB00[];
extern char D_0069DB08[];
extern char D_0069DB10[];

extern "C" void func_0032B5C0(SS *arg0);
extern "C" SS *func_0032B808(SS *arg0, const char *arg1);
extern "C" SS *func_0032B658(SS *self, SS *str);
extern "C" Str *adhoc__returnArgument0_0032B8C0(SS *arg0);
extern "C" const char *adhoc__forwardWordAt0x10ToHSymID_GetName(SV *arg0);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *r);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

extern "C" Str *hLocalVariable__toString(Str *arg0, SV *arg1) {
    SS ss;
    SS tmp;
    func_0032B5C0(&ss);
    SS *t = func_0032B808(&ss, D_0069DAF0);
    const char *nm = adhoc__forwardWordAt0x10ToHSymID_GetName(arg1);
    func_0032B808(func_0032B808(t, nm), D_0069DB00);
    {
        Val *v = arg1->val;
        if (v == 0) {
            func_0032B808(&ss, D_0069DB08);
        } else {
            VEntry *e = (VEntry *)(v->vtbl + 0x18);
            e->fn(&tmp, (char *)v + e->delta);
            func_0032B658(&ss, &tmp);
            {
                SS *pt = &tmp;
                Rep *q = (Rep *)(*(s32 *)&pt->p - 0x10);
                if (--q->ref == 0) {
                    s32 cap = q->cap + 0x10;
                    adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
                }
            }
        }
    }
    func_0032B808(&ss, D_0069DB10);
    {
        s32 p = *(s32 *)&adhoc__returnArgument0_0032B8C0(&ss)->p;
        Rep *r = (Rep *)(p - 0x10);
        s32 d = p;
        if (r->sel != 0) {
            d = (s32)func_005C2560(r);
        } else {
            r->ref++;
        }
        *(s32 *)&arg0->p = d;
    }
    {
        Rep *q = (Rep *)(*(s32 *)&ss.p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    return arg0;
}
