/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Tokenizer of the text reader (inferred). Skips blanks and comments (func_0020FAD8 reads a
 * character with comments removed, func_0020E670 reads a raw one, func_0020E6F8 pushes one back),
 * clears the token string and reads one token into it:
 *   0x100  identifier ([A-Za-z_][A-Za-z0-9_]*) or a 'single-quoted' raw word;
 *   0x101  number: optional sign, 0x/0b/0 hex, binary and octal, decimal with fraction and
 *          exponent, or a leading-dot fraction;
 *   0x102  "double-quoted" string, backslash escapes decoded by func_0020EE38;
 *   -1     end of input; any other character is returned as itself (token = that character).
 * Characters that end a token are pushed back. Token strings are libstdc++ v2 basic_string
 * (func_005CB368 = replace(pos, n1, n2, c), func_005CB5A0 = the copy-on-write unshare).
 */
typedef unsigned int u32;
struct Reader;
struct Rep { u32 len, cap, ref, sel; };
struct Str { char *p; };

extern "C" const unsigned char _ctype_[];
extern "C" int func_0020E670(Reader *);
extern "C" void func_0020E6F8(Reader *, int) throw();
extern "C" int func_0020EE38(int);
extern "C" int func_0020FAD8(Reader *);
extern "C" Str *func_005CB368(Str *, u32, u32, u32, char);
extern "C" void func_005CB5A0(Str *, u32, int);

static inline int ctype(int c) { return (_ctype_ + 1)[c]; }
static inline int isDigit(int c) { return ctype(c) & 4; }
static inline int isHex(int c) { return ctype(c) & 0x44; }
static inline bool inRange(int c, int lo, int n) { return (u32)(c - lo) < (u32)n; }
static inline bool isBin(int c) { return inRange(c, '0', 2); }
static inline bool isOct(int c) { return inRange(c, '0', 8); }
static inline bool isIdent(int c) { return (ctype(c) & 7) || c == '_'; }
static inline Rep *rep(Str *s) { return (Rep *)s->p - 1; }
static inline void append(Str *s, char c) { func_005CB368(s, rep(s)->len, 0, 1, c); }
static inline void assign(Str *s, char c) { func_005CB368(s, 0, (u32)-1, 1, c); }
static inline char &at(Str *s, u32 i) {
    if (rep(s)->ref > 1)
        func_005CB5A0(s, rep(s)->len, 1);
    rep(s)->sel = 1;
    return s->p[i];
}

/* Optional exponent after the digits of a number, then the token ends: e/E with an optional
   sign and at least one digit, otherwise the characters read are pushed back. */
#define LEX_EXPONENT() \
    if (c == 'e' || c == 'E') {                     \
        int e = c;                                  \
        c = func_0020FAD8(r);                       \
        if (c == '+' || c == '-') {                 \
            int sign = c;                           \
            c = func_0020FAD8(r);                   \
            if (isDigit(c)) {                       \
                append(tok, e);                     \
                append(tok, sign);                  \
                do {                                \
                    append(tok, c);                 \
                    c = func_0020FAD8(r);           \
                } while (c != -1 && isDigit(c));    \
                func_0020E6F8(r, c);                \
                return 0x101;                       \
            }                                       \
            func_0020E6F8(r, c);                    \
            func_0020E6F8(r, sign);                 \
            func_0020E6F8(r, e);                    \
        } else if (isDigit(c)) {                    \
            append(tok, e);                         \
            do {                                    \
                append(tok, c);                     \
                c = func_0020FAD8(r);               \
            } while (c != -1 && isDigit(c));        \
            func_0020E6F8(r, c);                    \
            return 0x101;                           \
        } else {                                    \
            func_0020E6F8(r, c);                    \
            func_0020E6F8(r, e);                    \
        }                                           \
    } else {                                        \
        func_0020E6F8(r, c);                        \
    }                                               \
    return 0x101

/* Fraction digits after a '.' (c is the first digit), then the exponent. */
static inline int lexFraction(Reader *r, Str *tok, int c) {
    append(tok, '.');
    do {
        append(tok, c);
        c = func_0020FAD8(r);
    } while (c != -1 && isDigit(c));
    LEX_EXPONENT();
}

extern "C" int func_0020EEB8(Reader *r, Str *tok) {
    int c;
    do {
        c = func_0020FAD8(r);
    } while (ctype(c) & 8);
    if (c == -1)
        return c;
    func_005CB368(tok, 0, (u32)-1, 0, 0);

    if ((ctype(c) & 3) || c == '_') {
        do {
            append(tok, c);
            c = func_0020FAD8(r);
        } while (c != -1 && isIdent(c));
        func_0020E6F8(r, c);
        return 0x100;
    }
    if (c == '\'') {
        while ((c = func_0020E670(r)) != -1 && c != '\'')
            append(tok, c);
        return c == -1 ? -1 : 0x100;
    }
    if (c == '-' || c == '+') {
        append(tok, c);
        c = func_0020FAD8(r);
        if (!isDigit(c) && c != '.') {
            func_0020E6F8(r, c);
            c = at(tok, 0);
        }
    }
    if (c == '0') {
        c = func_0020FAD8(r);
        if (c == 'x' || c == 'X') {
            int x = c;
            c = func_0020FAD8(r);
            if (isHex(c)) {
                do {
                    append(tok, c);
                    c = func_0020FAD8(r);
                } while (c != -1 && isHex(c));
                func_0020E6F8(r, c);
                return 0x101;
            }
            func_0020E6F8(r, c);
            func_0020E6F8(r, x);
        } else if (c == 'b' || c == 'B') {
            int b = c;
            c = func_0020FAD8(r);
            if (isBin(c)) {
                do {
                    append(tok, c);
                    c = func_0020FAD8(r);
                } while (c != -1 && isBin(c));
                func_0020E6F8(r, c);
                return 0x101;
            }
            func_0020E6F8(r, c);
            func_0020E6F8(r, b);
        } else if (isOct(c)) {
            do {
                append(tok, c);
                c = func_0020FAD8(r);
            } while (c != -1 && isOct(c));
            func_0020E6F8(r, c);
            return 0x101;
        } else {
            func_0020E6F8(r, c);
        }
        c = '0';
    }
    if (isDigit(c)) {
        do {
            append(tok, c);
            c = func_0020FAD8(r);
        } while (c != -1 && isDigit(c));
        if (c == '.') {
            c = func_0020FAD8(r);
            if (isDigit(c)) {
                append(tok, '.');
                do {
                    append(tok, c);
                    c = func_0020FAD8(r);
                } while (c != -1 && isDigit(c));
            }
            LEX_EXPONENT();
        }
        LEX_EXPONENT();
    }
    if (c == '.') {
        c = func_0020FAD8(r);
        if (isDigit(c))
            return lexFraction(r, tok, c);
        func_0020E6F8(r, c);
        assign(tok, '.');
        return '.';
    }
    if (c == '"') {
        for (;;) {
            c = func_0020E670(r);
            if (c == -1)
                return c;
            if (c == '"')
                break;
            if (c == '\\') {
                c = func_0020EE38(func_0020E670(r));
                if (c == -1)
                    return c;
            }
            if (c != 0)
                append(tok, c);
        }
        return 0x102;
    }
    assign(tok, c);
    return c;
}
