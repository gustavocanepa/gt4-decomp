/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
extern "C" {
void mCalendarHandle__destroy(void *, int) throw();
void mCalendar__initHandleFromCast(void *, void *) throw();
void gamedata__forwardWordAt0x10_001375B0(void *, s32 *, s32 *, s32 *);
void hArrayHandle__destroy(void *, int);
void *func_002EEEB0(void *, void *, void *);
void hArray__allocateHandle_002EFBF0(void *);
void HInt__dtor(void *, int);
void adhoc__boxInt(void *, s32);
void RefHandle__destroy_00309378(void *, s32);
void RefCounter__retain(void *);
void RefCounter__release(void *);

void MCalendar__get_today(void **arg0, void *arg1) {
    s32 v[3];
    void *h[4];
    void *tmp[4];
    void *a[4];
    void *b[4];
    void *c[4];
    void **ph = h;
    mCalendar__initHandleFromCast(ph, arg1);
    gamedata__forwardWordAt0x10_001375B0(ph[0], &v[0], &v[1], &v[2]);
    mCalendarHandle__destroy(ph, 2);
    hArray__allocateHandle_002EFBF0(ph);
    void *s2 = ph[0];
    void **pt = tmp;
    adhoc__boxInt(a, v[0]);
    func_002EEEB0(pt, s2, a);
    RefHandle__destroy_00309378(pt, 2);
    HInt__dtor(a, 2);
    s2 = ph[0];
    adhoc__boxInt(b, v[1]);
    func_002EEEB0(pt, s2, b);
    RefHandle__destroy_00309378(pt, 2);
    HInt__dtor(b, 2);
    s2 = ph[0];
    adhoc__boxInt(c, v[2]);
    func_002EEEB0(pt, s2, c);
    RefHandle__destroy_00309378(pt, 2);
    HInt__dtor(c, 2);
    if (arg0 != ph) {
        void *p = ph[0];
        if (p != 0) RefCounter__retain(p);
        if (*arg0 != 0) RefCounter__release(*arg0);
        *arg0 = p;
    }
    hArrayHandle__destroy(ph, 2);
}
}
