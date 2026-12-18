/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct V4 { char pad[0x10]; };
struct H { void *p; char pad[0xC]; };
extern "C" {
void mCarGarageHandle__destroy(void *, int) throw();
void mCarGarage__initHandleFromCast(void *) throw();
s32 func_00145C08(void *);
void func_00145C30(void *, V4 *, s32);
void func_002030A0(V4 *);
void ui__destroyAndDeleteIfOwned(V4 *, int);
void mColorObjectHandle__destroy(void *, int);
void mColorObject__allocateHandle_00204558(void *, V4 *);
void hArrayHandle__destroy(void *, int);
void *func_002EEEB0(void *, void *, void *);
void hArray__allocateHandle_002EFBF0(void *);
void RefHandle__destroy_00309378(void *, s32);
void RefCounter__retain(void *);
void RefCounter__release(void *);

void MCarGarage__getAllColors(void **arg0) {
    void *obj;
    V4 arr[64];
    H h;
    H tmp;
    V4 v;
    int i;
    mCarGarage__initHandleFromCast(&obj);
    s32 n = func_00145C08(obj);
    V4 *pp = arr;
    for (i = 63; i != -1; i--) { func_002030A0(pp); pp++; }
    func_00145C30(obj, arr, 0x40);
    H *ph = &h;
    hArray__allocateHandle_002EFBF0(ph);
    H *p_tmp;
    if (n > 0) {
        p_tmp = &tmp;
        V4 *q = arr;
        i = n;
        do {
            void *hp = ph->p;
            i--;
            mColorObject__allocateHandle_00204558(&v, q);
            func_002EEEB0(p_tmp, hp, &v);
            q++;
            RefHandle__destroy_00309378(p_tmp, 2);
            mColorObjectHandle__destroy(&v, 2);
        } while (i != 0);
    }
    if (arg0 != &ph->p) {
        void *p = ph->p;
        if (p != 0) RefCounter__retain(p);
        if (*arg0 != 0) RefCounter__release(*arg0);
        *arg0 = p;
    }
    hArrayHandle__destroy(ph, 2);
    V4 *c = (V4 *)ph;
    if (arr != c) {
        do {
            c--;
            ui__destroyAndDeleteIfOwned(c, 2);
        } while (arr != c);
    }
    mCarGarageHandle__destroy(&obj, 2);
}
}
