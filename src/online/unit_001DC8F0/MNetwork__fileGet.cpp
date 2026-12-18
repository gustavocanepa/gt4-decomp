#include "types.h"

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

struct VEntryI {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct VEntryV {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

extern char D_006959D8[];
extern Rep D_00659FA8;

extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, void *);
extern "C" unsigned char *func_001F7B58(void *, s32 *);
extern "C" void func_001F7CB8(void *, void *, const char *, s32, s32, s32, s32, s32);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" s32 hArray__size(void *);
extern "C" VObj **HArray__operator_index(void *, s32);
extern "C" s32 hStringHandle__initRetained(void *, s32 *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" void free(void *);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(void *, unsigned, unsigned, const char *, unsigned);

static inline void str_release(Str *s) {
    Rep *q = ((Rep **)s)[0] - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_006959D8;
    t->p[len] = 0;
    return t->p;
}

static inline s32 vcall58(VObj *o) {
    VEntryI *e = (VEntryI *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

extern "C" void MNetwork__fileGet(void **arg0, void *arg1, s32 arg2, VObj **arg3) {
    Str sp0;
    if (arg2 > 0) {
        Str t;
        Str h20;
        s32 sz30;
        Str h40;
        Str s50;
        s32 z60;
        s32 z64;
        s32 z68;
        Str *pt;
        const char *c;
        mNetwork__initHandleFromCast(&sp0, arg1);
        pt = &t;
        vcall18(pt, *arg3);
        c = c_str(pt);
        str_release(pt);
        func_001F7CB8(pt, sp0.p, c, 0, 100000000, -1, 0, 1);
        if (pt->p == 0) {
            Str *ph = &h20;
            z60 = 0;
            hStringHandle__initRetained(ph, &z60);
            if ((void *)arg0 != (void *)ph) {
                void *p = ph->p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            hStringHandle__destroy(ph, 2);
            hArrayHandle__destroy(pt, 2);
            mNetworkHandle__destroy(&sp0, 2);
        } else if (hArray__size(pt->p) == 0) {
            Str *ph = &h20;
            z64 = 0;
            hStringHandle__initRetained(ph, &z64);
            if ((void *)arg0 != (void *)ph) {
                void *p = ph->p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            hStringHandle__destroy(ph, 2);
            hArrayHandle__destroy(pt, 2);
            mNetworkHandle__destroy(&sp0, 2);
        } else {
            unsigned char *data;
            Str *p20;
            VObj **src = HArray__operator_index(pt, 0);
            p20 = &h20;
            hArray__initHandleFromCast(p20, src);
            sz30 = vcall58(*HArray__operator_index(p20, 1));
            data = func_001F7B58(sp0.p, &sz30);
            if (data == 0) {
                Str *ph = &h40;
                z68 = 0;
                hStringHandle__initRetained(ph, &z68);
                if ((void *)arg0 != (void *)ph) {
                    void *p = ph->p;
                    if (p != 0) {
                        RefCounter__retain(p);
                    }
                    if (*arg0 != 0) {
                        RefCounter__release(*arg0);
                    }
                    *arg0 = p;
                }
                hStringHandle__destroy(ph, 2);
                hArrayHandle__destroy(p20, 2);
                hArrayHandle__destroy(pt, 2);
                mNetworkHandle__destroy(&sp0, 2);
            } else {
                Str *pq = &s50;
                Str *ph;
                s32 len = sz30;
                Rep *r = &D_00659FA8;
                char *d;
                if (r->sel != 0) {
                    d = func_005C2560(r);
                } else {
                    d = (char *)(r + 1);
                    r->ref++;
                }
                pq->p = d;
                func_005C2630(pq, 0, -1, (const char *)data, len);
                ph = &h40;
                hString__allocateHandle(ph, pq);
                if ((void *)arg0 != (void *)ph) {
                    void *p = ph->p;
                    if (p != 0) {
                        RefCounter__retain(p);
                    }
                    if (*arg0 != 0) {
                        RefCounter__release(*arg0);
                    }
                    *arg0 = p;
                }
                hStringHandle__destroy(ph, 2);
                str_release(pq);
                free(data);
                hArrayHandle__destroy(p20, 2);
                hArrayHandle__destroy(pt, 2);
                mNetworkHandle__destroy(&sp0, 2);
            }
        }
    }
}
