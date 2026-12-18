/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;
extern "C" void mShellHandle__destroy(void *, int) throw();
extern "C" void mShell__initHandleFromCast(void *) throw();
extern "C" void func_0023C0D0(void *, u8 *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" u8 *adhoc__add0x10ToInput_00314920(void *);

extern "C" void MShell__execute(void *arg0, void *arg1, int arg2, char *arg3) {
    void *sp[4];
    void *sp10[4];
    void *sp20[4];
    if (arg2 > 0) {
        mShell__initHandleFromCast(sp);
        void **p = sp10;
        hString__initHandleFromCast(p, arg3);
        void **q;
        if (arg2 >= 2) {
            q = sp20;
            mWidget__initHandleFromCast(q, arg3 + 4);
            void *h = sp[0];
            func_0023C0D0(h, adhoc__add0x10ToInput_00314920(p[0]), q[0]);
            mWidgetHandle__destroy(q, 2);
        } else {
            void *h = sp[0];
            func_0023C0D0(h, adhoc__add0x10ToInput_00314920(p[0]), 0);
        }
        hStringHandle__destroy(p, 2);
        mShellHandle__destroy(sp, 2);
    }
}
