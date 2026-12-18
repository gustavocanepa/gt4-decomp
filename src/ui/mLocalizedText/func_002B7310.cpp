/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int Size;
// libstdc++ v2-style representation: four words preceding character data.
struct LocalizedTextStringRep { Size len, res, ref; bool selfish; };
struct LocalizedTextAllocTag { const char *name; };
extern LocalizedTextStringRep D_00659FA8;
extern char D_0069DED8[], D_0069C118[], D_008386A8[];
extern "C" void libstream__pass1AsArg1_005769F0(void *);
extern "C" void libstream__pass1AsArg1_00576A28(void *);
extern "C" char *func_005C2560(LocalizedTextStringRep *);
extern "C" Size func_0057F260(const char *) throw();
extern "C" void *func_005C2630(void *, Size, Size, const char *, Size);
extern "C" LocalizedTextAllocTag *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
namespace {
struct String {
    char *dat;
    LocalizedTextStringRep *rep() const { return (LocalizedTextStringRep *)dat-1; }
    Size length() const { return rep()->len; }
    bool empty() const { return length()==0; }
    static char *data(LocalizedTextStringRep *p) { return (char *)(p+1); }
    static char *grab(LocalizedTextStringRep *p) {
        if (p->selfish)
            return func_005C2560(p);
        ++p->ref;
        return data(p);
    }
    static void release(LocalizedTextStringRep *p) {
        if (--p->ref == 0) {
            int size = p->res + sizeof(LocalizedTextStringRep);
            adhoc__deallocateAligned(p, size, 4, typeInfo__Char()->name);
        }
    }
    const char *c_str() const {
        if (length() == 0)
            return D_0069DED8;
        data(rep())[length()] = 0;
        return data(rep());
    }
    String():dat(grab(&D_00659FA8)) {}
    String(const char *s):dat(grab(&D_00659FA8)) { assign(s); }
    String(const String &s):dat(grab(s.rep())) {}
    ~String() { release(rep()); }
    String &assign(const char *s) {
        func_005C2630(this, 0, (Size)-1, s, func_0057F260(s));
        return *this;
    }
    String &operator=(const char *s) { return assign(s); }
    String &assign(const String &s) {
        if (&s != this) {
            release(rep());
            dat = grab(s.rep());
        }
        return *this;
    }
    String &operator=(const String &s) { return assign(s); }
};
// Only the string member at offset 0xC is established here.
struct Obj { char unknown[12]; String text; };
}
extern "C" void func_002B7310(Obj *self,const String *src) {
    libstream__pass1AsArg1_005769F0(D_008386A8);
    // Empty localized text is represented by a single space.
    if (src->empty())
        self->text = String(D_0069C118);
    else
        self->text = src->c_str();
    libstream__pass1AsArg1_00576A28(D_008386A8);
}
