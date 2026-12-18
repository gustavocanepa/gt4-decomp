/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct E { short d; short pad; s32 (*fn)(void *, s32); };
struct VObj { char pad[4]; char *vt; };
struct H { VObj *p; char pad[0xC]; };
struct W { s32 v; char pad[0xC]; };
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mOptionMenuHandle__destroy(void *, int) throw();
extern "C" void mOptionMenu__initHandleFromCast(void *, s32) throw();
extern "C" void func_002C9B68(s32, s32, s32 *, s32);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" s32 hArray__size(void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, s32);
extern "C" int adhoc__readWordAt0x10_002FE250(s32);
extern "C" void free(void *) throw();
extern "C" s32 *malloc(s32) throw();
extern "C" void MOptionMenu__setInsensitive(void *arg0, s32 arg1, s32 n, char *list) {
    if (n < 2) return;
    s32 sp0[4];
    H arr;
    W w;
    mRenderContext__initHandleFromCast(sp0, list);
    H *pa = &arr;
    s32 i = 0;
    hArray__initHandleFromCast(pa, list + 4);
    s32 cnt = hArray__size(pa->p);
    s32 *buf = malloc(cnt * 4);
    W *pw;
    if (cnt > 0) {
        pw = &w;
        s32 *q = buf;
        do {
            W *lw = &w;
            VObj *o = pa->p;
            E *e = (E *)(o->vt + 0x70);
            s32 idx = i;
            i++;
            hInt__initHandleFromCast(lw, e->fn((char *)o + e->d, idx));
            *q = adhoc__readWordAt0x10_002FE250(lw->v) != 0;
            q++;
            HInt__dtor(lw, 2);
        } while (i < cnt);
    } else {
        pw = &w;
    }
    mOptionMenu__initHandleFromCast(pw, arg1);
    func_002C9B68(pw->v, sp0[0], buf, cnt);
    mOptionMenuHandle__destroy(pw, 2);
    free(buf);
    hArrayHandle__destroy(pa, 2);
    mRenderContextHandle__destroy(sp0, 2);
}
