/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Bits { unsigned lo : 6; unsigned f6 : 1; };
struct Obj { char pad[0xB4]; union { s32 b4; Bits bits; }; };
struct VT { char pad[4]; char *tbl; };
struct E { s16 delta; s16 index; s32 (*fn)(void *); };
struct Host { char pad[4]; char *vtbl; };

extern "C" void mFlashFaceHandle__destroy(void *, int) throw();
extern "C" s32 mFlashFace__initHandleFromCast(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MFlashFace__get_repeat(s32 *arg0, void *arg1, s32 arg2, Host **arg3) {
    s32 buf[4];
    s32 tmp[4];
    if (arg2 > 0) {
        mFlashFace__initHandleFromCast(buf, arg1);
        Host *o = *arg3;
        Obj *p = (Obj *)buf[0];
        E *e = (E *)(o->vtbl + 0x58);
        s32 r = e->fn((char *)o + e->delta);
        p->bits.f6 = (r != 0);
        mFlashFaceHandle__destroy(buf, 2);
        return;
    }
    s32 *t = tmp;
    mFlashFace__initHandleFromCast(t, arg1);
    Obj *q = (Obj *)t[0];
    adhoc__boxInt(buf, (q->b4 >> 6) & 1);
    if (arg0 != buf) {
        s32 nv = buf[0];
        if (nv != 0)
            RefCounter__retain(nv);
        if (*arg0 != 0)
            RefCounter__release(*arg0);
        *arg0 = nv;
    }
    HInt__dtor(buf, 2);
    mFlashFaceHandle__destroy(t, 2);
}
