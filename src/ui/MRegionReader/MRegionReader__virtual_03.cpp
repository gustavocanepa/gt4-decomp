/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Virtual slot 3 of MRegionReader (inferred from the symbol name): same token loop as the other readers, producing 4 floats for a region.
 * The keyword it tests is D_0069C8B8 (func_005CD320 compares it with the tag at position 0); fallback text for an empty token is D_0069C8C0.
 * Tokens come from func_0020EEA0 until -1 or '}' (0x7D) and are converted with runtime__passZeroAsArg1_005A2F70; up to 4 values, copied to the float array
 * that dest holds at +4. A missing '}' is skipped over with func_0020FC58(lexer, 1). Which four fields a region has is unknown (no field names recovered). */
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct Holder {
    char pad[4];
    f32 *out;
};

extern Rep D_00659FA8;
extern char D_0069C8B8[];
extern char D_0069C8C0[];

extern "C" s32 func_0020EEA0(void *lexer, Str *tokenStr);
extern "C" void func_0020FC58(void *emptyRep, int depth);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 func_0057F260(const char *tokenStr) throw();
extern "C" double runtime__passZeroAsArg1_005A2F70(const char *tokenStr);
extern "C" void func_005A48D8(void *p, s32 values, u32 n);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *emptyRep);
extern "C" s32 func_005CD320(void *self, const char *tokenStr, u32 pos, u32 n);

extern "C" void MRegionReader__virtual_03(Holder *dest, void *lexer, void *tagName) {
    Str tokenStr;
    f32 values[4];
    if (func_005CD320(tagName, D_0069C8B8, 0, func_0057F260(D_0069C8B8)) == 0) {
        Rep *emptyRep = &D_00659FA8;
        char *data;
        s32 count;
        s32 tokenType;
        if (emptyRep->sel != 0) {
            data = func_005C2560(emptyRep);
        } else {
            data = (char *)(emptyRep + 1);
            emptyRep->ref++;
        }
        tokenStr.p = data;
        func_0020EEA0(lexer, &tokenStr);
        count = 0;
        func_005A48D8(values, 0, 0x10);
        while ((tokenType = func_0020EEA0(lexer, &tokenStr)) != -1 && tokenType != 0x7D) {
            const char *tokenText = D_0069C8C0;
            if (*(s32 *)(tokenStr.p - 0x10) != 0) {
                tokenStr.p[*(s32 *)(tokenStr.p - 0x10)] = 0;
                tokenText = tokenStr.p;
            }
            values[count++] = (f32)runtime__passZeroAsArg1_005A2F70(tokenText);
            if (count >= 4) {
                break;
            }
        }
        if (tokenType != 0x7D) {
            func_0020FC58(lexer, 1);
        }
        dest->out[0] = values[0];
        dest->out[1] = values[1];
        dest->out[2] = values[2];
        dest->out[3] = values[3];
        {
            Rep *rep = (Rep *)(tokenStr.p - 0x10);
            if (--rep->ref == 0) {
                s32 cap = rep->cap + 0x10;
                adhoc__deallocateAligned(rep, cap, 4, typeInfo__Char()->name);
            }
        }
    }
}
