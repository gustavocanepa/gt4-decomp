/* compiler: ee-gcc2.96-no-strict-aliasing */
/* printf-style formatter: walks the format string with func_00493438, sends literal runs to the output callback, and
 * parses flags, width, precision (a '*' precision writes into the width, as in the original), the h/l/L size and the
 * conversion, fetching arguments with va_arg. Returns the total written or -1 on an output error. The float
 * (E G e f g) and pointer/count (n p) conversions only consume their argument. */
typedef unsigned long long u64;
typedef long long s64;
struct Ctx { char pad[0x74]; int esc; char pad2[0xA0 - 0x78]; int state; };
typedef int (*OutFn)(int, char *, Ctx *);
extern "C" int func_00493438(const unsigned char **, int *) throw();
extern "C" int func_00493B78(const unsigned char **) throw();
extern "C" int func_00493918(OutFn, char **, Ctx *, int, int, int, u64, int, int) throw();
extern "C" int func_00493A28(OutFn, char **, Ctx *, int, int, int, u64, int) throw();
extern "C" int func_00493AB0(OutFn, char **, Ctx *, int, int, int, u64, int) throw();
extern "C" int func_00493468(OutFn, char **, Ctx *, int, int, int, const char *) throw();

extern "C" int func_00493C70(Ctx *ctx, OutFn out, char *dst, const unsigned char *fmt, __builtin_va_list ap) {
    int total = 0;
    int c, n;
    int flags;
    ctx->state = -1;
    while (c = func_00493438(&fmt, &n), total += n, c != 0) {
        if (ctx->esc == 0) {
            if (out(c, dst, ctx)) return -1;
            if (dst) dst++;
            continue;
        }
        if (c == '%') {
            flags = 0;
            if (*fmt != c) goto spec;
            fmt++;
        }
        if (out(c, dst, ctx)) return -1;
        if (dst) dst++;
        continue;
    spec:
    {
        const unsigned char *start = fmt;
        int width, prec, size, r;
        for (;; fmt++) {
            c = *fmt;
            switch (c) {
            case '-': flags |= 1; continue;
            case '+': flags |= 2; continue;
            case '0': flags |= 4; continue;
            case ' ': flags |= 8; continue;
            case '#': flags |= 0x10; continue;
            }
            break;
        }
        width = -1;
        if (c >= '0' && c <= '9') {
            width = func_00493B78(&fmt);
            c = *fmt;
        } else if (c == '*') {
            fmt++;
            width = __builtin_va_arg(ap, int);
            c = *fmt;
        }
        prec = -1;
        if (c == '.') {
            c = *++fmt;
            if (c >= '0' && c <= '9') {
                prec = func_00493B78(&fmt);
            } else if (c == '*') {
                fmt++;
                width = __builtin_va_arg(ap, int);
            }
        }
        switch (*fmt++) {
        case 'h': size = 1; break;
        case 'l': size = 2; break;
        case 'L': size = 3; break;
        default: size = 0; fmt--; break;
        }
        c = *fmt++;
        switch (c) {
        case 'X': case 'd': case 'i': case 'o': case 't': case 'u': case 'x': {
            u64 val;
            s64 sval;
            int sign;
            switch (size) {
            case 1:
                sval = __builtin_va_arg(ap, int); val = sval & 0xFFFF;
                break;
            case 3:
                val = __builtin_va_arg(ap, u64);
                sval = val;
                break;
            default:
                sval = __builtin_va_arg(ap, int); val = sval & 0xFFFFFFFFu;
                break;
            }
            sign = 0;
            if (sval < 0 && (c == 'd' || c == 'i' || c == 't')) {
                val = -sval;
                sign = '-';
            }
            switch (c) {
            case 'd': case 'u':
                r = func_00493918(out, &dst, ctx, flags, width, prec, val, sign, 0);
                break;
            case 't':
                r = func_00493918(out, &dst, ctx, flags, width, prec, val, sign, 1);
                break;
            case 'i': case 'o':
                r = func_00493A28(out, &dst, ctx, flags, width, prec, val, sign);
                break;
            case 'X': case 'x':
                r = func_00493AB0(out, &dst, ctx, flags, width, prec, val, c);
                break;
            default:
                r = 0;
                break;
            }
            if (r < 0) return -1;
            total += r;
            break;
        }
        case 'c':
            if (out(__builtin_va_arg(ap, int), dst, ctx)) return -1;
            if (dst) dst++;
            break;
        case 's':
            if (func_00493468(out, &dst, ctx, flags, width, prec, __builtin_va_arg(ap, const char *)) < 0) return -1;
            break;
        case 'E': case 'G': case 'e': case 'f': case 'g':
            __builtin_va_arg(ap, double);
            break;
        case 'n':
            __builtin_va_arg(ap, int *);
            break;
        case 'p':
            __builtin_va_arg(ap, void *);
            break;
        default:
            fmt = start;
            break;
        }
    }
    }
    if (dst) *dst = 0;
    return total;
}
