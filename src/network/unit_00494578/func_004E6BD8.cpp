/* compiler: ee-gcc2.96-stl */
/* pdistd-http client constructor: default fields, the user agent, the header, cookie and
 * parameter containers (SGI map<string, string> and list), the target and proxy URLs. Strings
 * are the gcc 2000-10-03 bastring with nilRep D_00659E20 (clone strobe__toUpper, replace
 * strobe__Any__setMember). */
extern "C" void free(void *) throw();
#include <stl_tree.h>
#include <stl_map.h>
#include <stl_list.h>
typedef unsigned int u32;
extern "C" char *strobe__toUpper(struct Rep *);
extern "C" u32 func_0057F260(const char *) throw();
extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_005A48D8(void *, int, u32);
struct Rep {
    u32 len, res, ref, selfish;
    char *data() { return (char *)(this + 1); }
    char *grab() { if (selfish) return strobe__toUpper(this); ++ref; return data(); }
};
extern Rep D_00659E20;
struct Str;
extern "C" Str *strobe__Any__setMember(Str *, u32, u32, const char *, u32);
struct Str {
    char *dat;
    Str() : dat(D_00659E20.grab()) {}
    Str(const char *s) : dat(D_00659E20.grab()) { assign(s); }
    Str &assign(const char *s, u32 n) { return *strobe__Any__setMember(this, 0, (u32)-1, s, n); }
    Str &assign(const char *s) { return assign(s, func_0057F260(s)); }
};

template <class T>
class GameAlloc {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef GameAlloc<U> other; };
    GameAlloc() throw() {}
    GameAlloc(const GameAlloc &) throw() {}
    template <class U> GameAlloc(const GameAlloc<U> &) throw() {}
    ~GameAlloc() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return n != 0 ? (T *)func_00575E60(0x10, n * sizeof(T)) : 0;
    }
    void deallocate(T *p, size_type) { free(p); }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
typedef pair<const Str, Str> Value;
typedef map<Str, Str, less<Str>, GameAlloc<Value> > Map;
typedef list<pair<Str, Str>, GameAlloc<pair<Str, Str> > > List;
struct URL {
    int kind; Str user, pass, host; int port; Str path;
    URL() : kind(0), port(0x50) {}
};

extern const char D_006BFF10[];
extern const char D_006BFF28[];   /* "" */

struct Http {
    int method;
    int f04;
    int f08;
    Str agent;
    int f10, f14, f18, f1C, f20, f24, f28, f2C;
    int form;
    int keepAlive;
    int f38;
    int f3C[3];
    int f48, f4C, f50;
    Str s54;
    Map headers;
    List params;
    Map m70;
    Map cookies;
    URL url;
    URL proxy;
    Str s0C0;
    Str s0C4;
    int fC8, fCC, fD0, fD4, fD8, fDC, fE0, fE4;
    Http();
};
extern "C" void func_004E73B0(Http *);

Http::Http()
    : method(0), f04(0), f08(0x100), agent(D_006BFF10), f10(0), f14(0), f18(0), f1C(0), f20(0),
      f24(2), f28(0x1E), f2C(0x708), form(1), keepAlive(1), f4C(0), f50(0),
      s0C0(D_006BFF28), s0C4(D_006BFF28),
      fC8(0), fCC(0), fD0(0), fD4(0), fD8(0), fDC(0), fE0(0), fE4(0) {
    f38 = 0;
    func_005A48D8(f3C, 0, 0xC);
    f3C[0] = 0;
    f48 = 0;
    func_004E73B0(this);
}
