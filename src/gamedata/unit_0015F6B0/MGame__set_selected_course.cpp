typedef int s32;

extern "C" void *mGame__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);

struct Sub {
    s32 pad[3];
    s32 c;
    s32 d;
    void setC(s32 v) { c = v; }
    void setD(s32 v) { d = v; }
};
struct Big {
    char pad[0x3A368];
    struct Sub sub;
};

extern "C" void HInt__dtor(void *, s32);
extern "C" void mGameHandle__destroy(void *, s32);

extern "C" void MGame__set_selected_course(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mGame__initHandleFromCast(buf0);
        p_s1 = buf1;
        hInt__initHandleFromCast(p_s1, arg3);
        struct Big *b = *(struct Big **)((char *)buf0[0] + 0x10);
        b->sub.setC(adhoc__readWordAt0x10_002FE250(*p_s1));
        HInt__dtor(p_s1, 0x2);
        mGameHandle__destroy(buf0, 0x2);
    }
}
