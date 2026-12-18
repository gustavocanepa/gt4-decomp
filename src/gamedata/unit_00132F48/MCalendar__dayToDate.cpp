/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
struct T { s16 lo; s16 hi; };
struct VEnt { s16 delta; s16 pad; s32 (*fn)(void *); };
struct VT { char pad[0x58]; VEnt e; };
struct VO { char pad[4]; VT *vt; };
extern "C" {
void hArrayHandle__destroy(void *, int);
void *func_002EEEB0(void *, void *, void *);
void hArray__allocateHandle_002EFBF0(void *);
void HInt__dtor(void *, int);
void adhoc__boxInt(void *, s32);
void RefHandle__initRetained_00309348(void *, void *);
void RefHandle__destroy_00309378(void *, s32);
void RefCounter__retain(void *);
void RefCounter__release(void *);
T func_00579898(s32);

void MCalendar__dayToDate(void **arg0, s32 arg1, VO **arg2) {
    if (arg1 > 0) {
        VO *o = *arg2;
        VEnt *e = &o->vt->e;
        T t = func_00579898(e->fn((char *)o + e->delta));
        void *h[4];
        void *tmp[4];
        void *a[4];
        void *b[4];
        void *c[4];
        void **ph = h;
        hArray__allocateHandle_002EFBF0(ph);
        void *s1 = ph[0];
        void **ptmp = tmp;
        adhoc__boxInt(a, t.lo);
        func_002EEEB0(ptmp, s1, a);
        RefHandle__destroy_00309378(ptmp, 2);
        HInt__dtor(a, 2);
        void *s1b = ph[0];
        adhoc__boxInt(b, (u8)t.hi);
        func_002EEEB0(ptmp, s1b, b);
        RefHandle__destroy_00309378(ptmp, 2);
        HInt__dtor(b, 2);
        void *s1c = ph[0];
        adhoc__boxInt(c, (u8)(t.hi >> 8));
        func_002EEEB0(ptmp, s1c, c);
        RefHandle__destroy_00309378(ptmp, 2);
        HInt__dtor(c, 2);
        if (arg0 != ph) {
            void *p = ph[0];
            if (p != 0) RefCounter__retain(p);
            if (*arg0 != 0) RefCounter__release(*arg0);
            *arg0 = p;
        }
        hArrayHandle__destroy(ph, 2);
    } else {
        void *hh[4];
        s32 z;
        z = 0;
        RefHandle__initRetained_00309348(hh, &z);
        if (arg0 != hh) {
            void *p = hh[0];
            if (p != 0) RefCounter__retain(p);
            if (*arg0 != 0) RefCounter__release(*arg0);
            *arg0 = p;
        }
        RefHandle__destroy_00309378(hh, 2);
    }
}
}
