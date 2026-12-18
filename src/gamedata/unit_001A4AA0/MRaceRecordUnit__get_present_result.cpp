/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Script property accessor MRaceRecordUnit present_result: with arguments (argCount > 0) it acts as the setter, converting the string in args[0] to a number with func_00431C60 and storing it in the bit field (style) of the record; the getter reads bits 8..11 of the first word; otherwise it acts as the getter and converts the stored value back to a name with func_00431C38, returning it as a new script string through *out (retain new, release old). The string/number table lookups are named only by position in the source; the semantics of the stored value are inferred from the accessor name. */
typedef int s32;
typedef unsigned int u32;
typedef short s16;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; char pad[0xC]; };
struct S00659988 { const char *name; };
struct VEntry { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VObj { char pad0[4]; VEntry *vtbl; };
struct Bits { u32 low:8; u32 style:4; u32 rest:20; };
struct HO { char pad[0x10]; Bits *f10; };

extern Rep D_00659FA8;
extern char D_00692A98[];

extern "C" void mRaceRecordUnitHandle__destroy(void *, int) throw();
extern "C" int mRaceRecordUnit__initHandleFromCast(void *, void *) throw();
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" const char *func_00431C38(int);
extern "C" s32 func_00431C60(const char *);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *, u32, u32, const char *, u32);

static inline void vcall(void *ret, VObj *o) {
    VEntry *e = &o->vtbl[3];
    e->fn(ret, (char *)o + e->delta);
}

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) {
        return D_00692A98;
    }
    s->p[len] = 0;
    return s->p;
}

static inline void release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 cap = q->cap + 0x10;
        adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
    }
}

struct Str2 { char *p; char pad[0x1C]; };

extern "C" void MRaceRecordUnit__get_present_result(s32 *out, void *object, s32 argCount, VObj **args) {
    s32 h[4];
    Str2 s1;
    Str s2;
    s32 hh[4];
    if (argCount > 0) {
        mRaceRecordUnit__initHandleFromCast(h, object);
        Bits *dst = ((HO *)(*(void **)h))->f10;
        vcall(&s1, args[0]);
        dst->style = func_00431C60(c_str((Str *)&s1));
        release((Str *)&s1);
        mRaceRecordUnitHandle__destroy(h, 2);
    } else {
        s32 *phh = hh;
        Str *ps = &s2;
        mRaceRecordUnit__initHandleFromCast(phh, object);
        HO *hp = *(HO **)phh;
        const char *name = func_00431C38((*(u32 *)hp->f10 >> 8) & 15);
        {
            Rep *r = &D_00659FA8;
            char *p;
            if (r->sel != 0) {
                p = func_005C2560(r);
            } else {
                p = (char *)(r + 1);
                r->ref++;
            }
            ps->p = p;
        }
        func_005C2630(ps, 0, -1, name, func_0057F260(name));
        hString__allocateHandle(h, ps);
        if (out != h) {
            s32 nv = h[0];
            if (nv != 0) RefCounter__retain(nv);
            if (*out != 0) RefCounter__release(*out);
            *out = nv;
        }
        hStringHandle__destroy(h, 2);
        release(ps);
        mRaceRecordUnitHandle__destroy(phh, 2);
    }
}
