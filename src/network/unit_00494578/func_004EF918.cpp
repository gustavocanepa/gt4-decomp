/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start((v), l)
#define va_arg(v, l) __builtin_va_arg((v), l)
#define va_end(v) __builtin_va_end(v)
struct Self { char pad[0x7C]; void *b; };
extern "C" int func_0056ECF8(void *, void *, int, int, const char *, int, int, ...);
extern "C" int func_004EF918(Self *s, int flag, int id, const char *name, int x, int y, ...) {
    int extra = 0;
    if (flag & 0x80) {
        va_list ap;
        va_start(ap, y);
        extra = va_arg(ap, int);
        va_end(ap);
    }
    return func_0056ECF8((char *)s + 4, s->b, flag, id, name, x, y, extra);
}
