/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct E { s16 delta; s16 index; s32 (*fn)(void *); };
struct Host { char pad[4]; char *vtbl; };

extern "C" void mQuickWorkHandle__destroy(void *, int) throw();
extern "C" s32 mQuickWork__initHandleFromCast(void *, void *) throw();
extern "C" s32 *func_00127B88(s32, s32);
extern "C" void func_00202C48(void *, s32);
extern "C" void ui__destroyAndDeleteIfOwned(void *, int);
extern "C" void mColorObjectHandle__destroy(void *, int);
extern "C" void mColorObject__allocateHandle_00204558(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *func_002EEEB0(void *, s32, void *);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MQuickWork__getColorChipInfo(s32 *arg0, void *arg1, s32 cnt, Host **pp) {
    s32 obj[4];
    s32 r10[4];
    s32 r20[4];
    s32 r30[4];
    s32 r40[4];
    s32 v;
    mQuickWork__initHandleFromCast(obj, arg1);
    v = 0;
    if (cnt > 0) {
        Host *o = *pp;
        E *e = (E *)(o->vtbl + 0x58);
        v = e->fn((char *)o + e->delta);
    }
    s32 i = 3;
    s32 *p = func_00127B88(obj[0], v);
    s32 *p10 = r10;
    hArray__allocateHandle_002EFBF0(p10);
    s32 *p20 = r20;
    s32 *p30 = r30;
    s32 *p40 = r40;
    do {
        s32 a = *p;
        p++;
        i--;
        func_00202C48(p20, a);
        s32 s0 = p10[0];
        mColorObject__allocateHandle_00204558(p40, p20);
        func_002EEEB0(p30, s0, p40);
        RefHandle__destroy_00309378(p30, 2);
        mColorObjectHandle__destroy(p40, 2);
        ui__destroyAndDeleteIfOwned(p20, 2);
    } while (i >= 0);
    if (arg0 != p10) {
        s32 nv = p10[0];
        if (nv != 0)
            RefCounter__retain(nv);
        if (*arg0 != 0)
            RefCounter__release(*arg0);
        *arg0 = nv;
    }
    hArrayHandle__destroy(p10, 2);
    mQuickWorkHandle__destroy(obj, 2);
}
