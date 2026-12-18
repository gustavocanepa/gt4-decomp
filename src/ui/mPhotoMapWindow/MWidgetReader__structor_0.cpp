/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
typedef int s32;
typedef unsigned int size_t;
struct Heap { const char *name; };
extern "C" Heap *typeInfo__Char(void) throw();
extern "C" void adhoc__deallocateAligned(void *ptr, size_t size, size_t align, const char *name) throw();
extern "C" size_t func_0057F260(const char *s) throw();
struct Rep;
extern "C" char *func_005C2560(Rep *r);
struct traits {
    static size_t length(const char *s) { return func_0057F260(s); }
};
struct Rep {
    size_t len, res, ref;
    bool selfish;
    char *data() { return reinterpret_cast<char *>(this + 1); }
    char *grab() { if (selfish) return clone(); ++ref; return data(); }
    void release() { if (--ref == 0) delete this; }
    inline static void operator delete(void *);
    char *clone() { return func_005C2560(this); }
};
extern Rep D_00659FA8;
struct String;
extern "C" String *func_005C2630(String *str, size_t pos, size_t n1, const char *s, size_t n2);
extern "C" s32 func_005CD320(const String *, const char *, size_t, size_t);
extern char D_00697480[];
struct String {
    char *dat;
    Rep *rep() const { return reinterpret_cast<Rep *>(dat) - 1; }
    String &replace(size_t pos, size_t n1, const char *s, size_t n2) { return *func_005C2630(this, pos, n1, s, n2); }
    String &assign(const char *s, size_t n) { return replace(0, (size_t)-1, s, n); }
    String &assign(const char *s) { return assign(s, traits::length(s)); }
    String(): dat(D_00659FA8.grab()) {}
    String(const String &str): dat(str.rep()->grab()) {}
    String(const char *s, size_t n): dat(D_00659FA8.grab()) { assign(s, n); }
    String(const char *s): dat(D_00659FA8.grab()) { assign(s); }
    ~String() { rep()->release(); }
    String &operator=(const String &str) {
        if (&str != this) { rep()->release(); dat = str.rep()->grab(); }
        return *this;
    }
    String &operator=(const char *s) { return assign(s); }
    s32 length() const { return rep()->len; }
    s32 compare(const char *s, size_t pos, size_t n) const { return func_005CD320(this, s, pos, n); }
    s32 compare(const char *s, size_t pos = 0) const { return compare(s, pos, traits::length(s)); }
    void terminate() const { dat[length()] = 0; }
    const char *c_str() const { if (length() == 0) return D_00697480; terminate(); return dat; }
};
struct GameAlloc {
    static void deallocate(void *p, size_t n) { adhoc__deallocateAligned(p, n, 4, typeInfo__Char()->name); }
};
inline void Rep::operator delete(void *ptr) {
    GameAlloc::deallocate(ptr, sizeof(Rep) + reinterpret_cast<Rep *>(ptr)->res);
}

static inline bool operator==(const String &a, const char *b) { return a.compare(b) == 0; }

struct Obj;
struct mComposite { char pad0[0xAC]; s32 childCount; };

struct MReader {
    char pad0[0xC];
    String token;
    String getToken() const { return token; }
};

extern "C" void MReaderBase__dtor(void *, s32);
extern "C" void MWidgetReader__initWordAt0x4AndPointerAt0x0(void *, void *);
extern char MboolReader__vtable[];
extern char MWidgetReader__vtable[];

/* Reads one attribute into the member it points at. */
struct MFieldReader {
    void *vtable;
    void *target;
    MFieldReader(void *t) : vtable(MboolReader__vtable), target(t) {}
    ~MFieldReader() { vtable = MboolReader__vtable; MReaderBase__dtor(this, 0); }
};

struct H;
extern "C" void RefHandle__initEmpty_002556B0(H *);
extern "C" void mWidgetHandle__destroy(H *, s32);
struct H {
    Obj *p;
    s32 pad[3];
    void init() { RefHandle__initEmpty_002556B0(this); }
    ~H() { mWidgetHandle__destroy(this, 2); }
    Obj *get() const { return p; }
};

struct MWidgetReader {
    void *vtable;
    s32 pad[3];
    /* The reader clears the handle it is about to fill itself: the handle has no constructor of its
       own, so the reader's address is evaluated before the handle's (the order of the two addresses
       hoisted in front of the loop). */
    MWidgetReader(H *h) { h->init(); MWidgetReader__initWordAt0x4AndPointerAt0x0(this, h); }
    ~MWidgetReader() { vtable = MWidgetReader__vtable; MReaderBase__dtor(this, 0); }
};

extern "C" s32 mSlideShowFace__virtual_61(mComposite *, MReader *);
extern "C" s32 func_0020FD38(MReader *, const String &, const MFieldReader &);
extern "C" s32 func_0020EEA0(MReader *, String *);
extern "C" s32 func_0024DB78(MWidgetReader *, MReader *);
extern "C" void ui__passZeroAsArg2(mComposite *, Obj *);
extern "C" void func_00206D18(mComposite *);
extern "C" s32 newlib__atoi(const char *);

extern char D_00697468[];
extern char D_00697470[];

extern "C" s32 MWidgetReader__structor_0(mComposite *self, MReader *r) {
    if (mSlideShowFace__virtual_61(self, r)) return 1;
    if (func_0020FD38(r, String(D_00697468), MFieldReader(&self->childCount))) return 1;
    if (r->getToken() == D_00697470) {
        func_00206D18(self);
        String s;
        if (func_0020EEA0(r, &s) == '[') {
            func_0020EEA0(r, &s);
            newlib__atoi(s.c_str());
            func_0020EEA0(r, &s);
            func_0020EEA0(r, &s);
            for (;;) {
                H h;
                MWidgetReader reader(&h);
                if (func_0024DB78(&reader, r) == '}') break;
                ui__passZeroAsArg2(self, h.get());
            }
        }
        return 1;
    }
    return 0;
}
