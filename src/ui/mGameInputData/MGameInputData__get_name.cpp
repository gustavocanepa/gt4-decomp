/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };

struct VT {
    char pad0[0x10];
    const char *(*fn)(int, char *, int);
    char pad14[2];
    u16 adj;
};

extern Rep D_00659FA8;
extern "C" void mGameInputDataHandle__destroy(void *, int);
extern "C" void mGameInputData__initHandleFromCast(void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_0057F260(const char *);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(void *);
extern "C" void *func_005C2630(void *, u32, u32, const char *, u32);

extern "C" void MGameInputData__get_name(s32 *arg0) {
    char buf[0x80];
    struct { VT *vt; s32 pad[3]; } obj;
    s32 s90[4];
    s32 sA0[4];
    typeof(obj) *po = &obj;
    mGameInputData__initHandleFromCast(po);
    s32 *pA0 = sA0;
    VT *vt = po->vt;
    const char *str = vt->fn(vt->adj, buf, 0x80);
    {
        Rep *d = &D_00659FA8;
        char *p;
        if (d->sel != 0) {
            p = func_005C2560(d);
        } else {
            p = (char *)(d + 1);
            d->ref++;
        }
        pA0[0] = (s32)p;
    }
    func_005C2630(pA0, 0, (u32)-1, str, func_0057F260(str));
    s32 *p90 = s90;
    hString__allocateHandle(p90, pA0);
    if (arg0 != p90) {
        s32 nv = p90[0];
        if (nv != 0)
            RefCounter__retain(nv);
        if (*arg0 != 0)
            RefCounter__release(*arg0);
        *arg0 = nv;
    }
    hStringHandle__destroy(p90, 2);
    {
        Rep *q = ((Rep *)pA0[0]) - 1;
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    mGameInputDataHandle__destroy(po, 2);
}
