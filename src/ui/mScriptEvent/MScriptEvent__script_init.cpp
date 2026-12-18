/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct H0;
struct H1;
struct H2;
struct H3;
struct H4;

extern "C" void mRenderContextHandle__destroy(H1 *, s32);
extern "C" void mRenderContext__initHandleFromCast(H1 *, void *);
extern "C" void mScriptEventHandle__destroy(H0 *, s32) throw();
extern "C" void mScriptEvent__initHandleFromCast(H0 *, s32) throw();
extern "C" void func_0023A5D0(void *, void *);
extern "C" void func_0023A688(void *, H4 *);
extern "C" void mWidgetHandle__destroy(H2 *, s32);
extern "C" void mWidget__initHandleFromCast(H2 *, void *);
extern "C" void ui__writeWordAt0x18_0028EA10(void *, void *);
extern "C" void func_0028EA70(void *, void *);
extern "C" void hArrayHandle__destroy(H4 *, s32);
extern "C" void hArray__initHandleFromCast(H4 *, void *);
extern "C" void hStringHandle__destroy(H3 *, s32);
extern "C" void hString__initHandleFromCast(H3 *, void *);
extern "C" void *adhoc__add0x10ToInput_00314920(void *);

struct H0 {
    void *p; char pad[12];
    H0(s32 a) { mScriptEvent__initHandleFromCast(this, a); }
    ~H0() { mScriptEventHandle__destroy(this, 2); }
};
struct H1 {
    void *p; char pad[12];
    H1(void *s) { mRenderContext__initHandleFromCast(this, s); }
    ~H1() { mRenderContextHandle__destroy(this, 2); }
};
struct H2 {
    void *p; char pad[12];
    H2(void *s) { mWidget__initHandleFromCast(this, s); }
    ~H2() { mWidgetHandle__destroy(this, 2); }
};
struct H3 {
    void *p; char pad[12];
    H3(void *s) { hString__initHandleFromCast(this, s); }
    ~H3() { hStringHandle__destroy(this, 2); }
};
struct H4 {
    void *p; char pad[12];
    H4(void *s) { hArray__initHandleFromCast(this, s); }
    ~H4() { hArrayHandle__destroy(this, 2); }
};

static inline void *ptr(void *h) { return *(void **)h; }

extern "C" void MScriptEvent__script_init(void *a0, s32 a1, s32 level, char *src) {
    if (level >= 3) {
        H0 h0(a1);
        H1 h1(src);
        ui__writeWordAt0x18_0028EA10(h0.p, ptr(&h1));
        H2 h2(src + 4);
        func_0028EA70(h0.p, ptr(&h2));
        H3 h3(src + 8);
        {
            void *tp = h0.p;
            func_0023A5D0(tp, adhoc__add0x10ToInput_00314920(ptr(&h3)));
        }
        if (level >= 4) {
            H4 h4(src + 0xC);
            func_0023A688(h0.p, &h4);
        }
    }
}
