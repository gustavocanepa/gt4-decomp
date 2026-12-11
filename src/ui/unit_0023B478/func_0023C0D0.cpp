/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Rep { int len, cap, ref, sel; };
struct Str { char *p; Str() {} Str(const Str &) throw(); };
struct Elem { char *p; };
struct Vec { int pad; Elem *begin, *end, *limit; };
struct H { void *p; };
struct H16 { void *p; H16() {} H16(const H16 &) throw(); void *get() const { return p; } };
struct Elem;
extern "C" int HSymID__GetID(Elem *);
struct Sym { int id; Sym(Elem *e) { id = HSymID__GetID(e); } Sym(const Sym &) throw(); };
struct Value : H { Value() throw() __asm__("func_0030BB18"); ~Value() __asm__("func_00309378"); };
struct Result : H16 { Result() throw() __asm__("func_0030BB18"); ~Result() __asm__("func_00309378"); };
struct IntValue : H16 { IntValue(int) throw() __asm__("func_002FE278"); ~IntValue() throw() __asm__("func_002FC870"); };
struct StrValue : H16 { StrValue(Elem *) throw() __asm__("func_00314B20"); ~StrValue() throw() __asm__("func_00312318"); };
struct Holder : H16 { Holder() throw() __asm__("func_002FA120"); ~Holder() throw() __asm__("func_002F9B38"); };
struct Net : H16 { Net() throw() __asm__("func_001DC8F0"); ~Net() throw() __asm__("func_001DC5F8"); };
struct Name : H16 { ~Name() throw() __asm__("func_00312318"); };
struct Obj { int zero; char *vt; };
struct Ent { short d, i; void *fn; };
struct Info { const char *name; };
extern char D_00698CA0[], D_00698CE8[], D_00698CF0[], D_00698D00[], D_00698D08[], D_00698D10[];
extern char D_00698D18[], D_00698D20[], D_00698D28[], D_00698D38[];
extern "C" int func_0023D230(void *, Str *, Vec *);
extern "C" void func_0023CA78(void *, const char *, const char *);
extern "C" int func_0023D630(void *, const char *, int *);
extern "C" int func_0057F238(const char *, const char *) throw();
extern "C" int HSymID__GetID(Elem *);
extern "C" void func_003069F8(void *, void *, const Sym &);
extern "C" void func_003285A8(void *);
extern "C" void func_003285F8(void *);
extern "C" void func_00326798(void *, int, int, const char *);
extern "C" Info *func_005C11A8();
extern "C" Info *func_005DC030() throw();
extern "C" void func_0030B410(void *, void *, const Sym &);
extern "C" char *func_005A609C(char *, const char *);
extern "C" int func_0057DA20(char *, const char *, ...);
extern "C" const char *func_001F15A0(void *);
extern "C" void func_001F13C0(void *, void *);
extern "C" const char *func_00314AD8(void *);

static inline Rep *rep(Elem *s) { return (Rep *)s->p - 1; }
static inline Rep *rep(Str *s) { return (Rep *)s->p - 1; }
static inline const char *cstr(Elem *s) {
    if (rep(s)->len == 0) return D_00698CA0;
    s->p[rep(s)->len] = 0;
    return s->p;
}
static inline const char *cstr(Str *s) { return cstr((Elem *)s); }
static inline void release(Elem *s) {
    Rep *r = rep(s);
    if (--r->ref == 0) { int size = r->cap + 0x10; func_00326798(r, size, 4, func_005C11A8()->name); }
}
struct Iter { Elem *p; Iter(Elem *q) : p(q) {} };
static inline void destroyRange(const Iter &first, Elem *last) {
    for (Elem *p = first.p; p != last; ++p) release(p);
}
static inline void deallocate(Elem *p, int n) {
    if (p) func_00326798(p, n * sizeof(Elem), 4, func_005DC030()->name);
}
static inline void destroy(Vec *v) {
    Elem *last = v->end;
    Iter first(v->begin);
    destroyRange(first, last);
    deallocate(v->begin, v->limit - v->begin);
}
static inline void assign(H *a, const H16 &b) {
    if (a != (const H *)&b) { void *p = b.p; if (p) func_003285A8(p); if (a->p) func_003285F8(a->p); a->p = p; }
}
static inline void call(void *o, H16 *ret, int argc, Value *args) {
    Ent *e = (Ent *)(((Obj *)o)->vt + 0xA8);
    ((void (*)(void *, H16 *, int, Value *))e->fn)((char *)o + e->d, ret, argc, args);
}
static inline void toString(Str *s, void *o) {
    Ent *e = (Ent *)(((Obj *)o)->vt + 0x18);
    ((void (*)(Str *, void *))e->fn)(s, (char *)o + e->d);
}
static inline int isTrue(void *o) {
    Ent *e = (Ent *)(((Obj *)o)->vt + 0x58);
    return ((int (*)(void *))e->fn)((char *)o + e->d);
}
static inline void makeArgs(void *self, Vec *tok, int first, Value *args, int argc) {
    for (int i = 0; i < argc; i++) {
        int num;
        if (func_0023D630(self, cstr(&tok->begin[i + first]), &num)) {
            assign(&args[i], IntValue(num));
        } else {
            assign(&args[i], StrValue(&tok->begin[i + first]));
        }
    }
}

struct Tokens : Vec {
    Tokens() { begin = 0; end = 0; limit = 0; }
    ~Tokens() { destroy(this); }
};

extern "C" void func_0023C0D0(void *self, Str *line, void *ctx) {
    Tokens tok;
    func_0023D230(self, line, &tok);
    int n = tok.end - tok.begin;
    if (n <= 0)
        return;
    {
        if (func_0057F238(cstr(&tok.begin[0]), D_00698CE8) == 0) {
            if (n <= 0)
                return;
            {
                func_0023CA78(self, cstr(line), 0);
                
                Str spare;
                (void)spare.p;
                Holder fn;
                if (ctx) {
                    func_003069F8(ctx, &fn, Sym(&tok.begin[1]));
                }
                if (fn.get() == 0) {
                    func_0023CA78(self, D_00698CF0, D_00698D00);
                } else {
                    Value args[8];
                    int argc = n - 2;
                    if (argc > 8) argc = 8;
                    for (int i = 0; i < argc; i++) {
                        int num;
                        int j = i + 2;
                        if (func_0023D630(self, cstr(&tok.begin[j]), &num))
                            assign(&args[i], IntValue(num));
                        else {
                            j = i + 2;
                            assign(&args[i], StrValue(&tok.begin[j]));
                        }
                    }
                    Result ret;
                    call(fn.get(), &ret, argc, args);
                    int ok = ret.get() != 0;
                    if (ok) {
                        Str s;
                        toString(&s, ret.get());
                        func_0023CA78(self, cstr(&s), 0);
                        release((Elem *)&s);
                    }
                }
            }
            return;
        } else {
            Holder obj;
            {
                Net net;
                func_0030B410(net.get(), &obj, Sym(&tok.begin[0]));
            }
            int ok2 = obj.get() != 0;
            if (ok2) {
                {
                    char msg[128];
                    if (func_0057F238(cstr(&tok.begin[0]), D_00698D08) == 0) {
                        Net net;
                        func_0057DA20(msg, D_00698D10, func_001F15A0(net.get()), cstr(line));
                    } else {
                        func_005A609C(msg, cstr(line));
                    }
                    func_0023CA78(self, msg, 0);
                }
                Value args[8];
                int argc = n - 1;
                if (argc > 8) argc = 8;
                for (int i = 0; i < argc; i++) {
                        int num;
                        int j = i + 1;
                        int ok = func_0023D630(self, cstr(&tok.begin[j]), &num);
                        j = i + 1;
                        if (ok)
                            assign(&args[i], IntValue(num));
                        else
                            assign(&args[i], StrValue(&tok.begin[j]));
                    }
                Result ret;
                call(obj.get(), &ret, argc, args);
                if (ret.get()) {
                    int bad = isTrue(ret.get()) ^ 1;
                    if (bad == 0) {
                        func_0023CA78(self, D_00698D18, D_00698D20);
                    } else {
                        Name s;
                        {
                            Net net;
                            func_001F13C0(&s, net.get());
                        }
                        char buf[128];
                        func_0057DA20(buf, D_00698D28, func_00314AD8(s.get()));
                        func_0023CA78(self, buf, D_00698D00);
                    }
                }
            } else {
                char msg[128];
                Elem *e0 = &tok.begin[0];
                func_0057DA20(msg, D_00698D38, cstr(e0));
                func_0023CA78(self, msg, D_00698D00);
            }
        }
    }
}
