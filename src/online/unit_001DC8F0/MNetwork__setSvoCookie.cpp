#include "types.h"
struct Rep { s32 len, cap, ref, sel; };
struct Str { char *p; char pad[12]; };
union Temp { Str s; s32 h[4]; };
extern char D_006959D8[];
extern "C" void mHttp__initHandleFromCast(void *, void *);
extern "C" void mHttpHandle__destroy(void *, s32);
extern "C" void func_004E83B8(void *, void *);
extern "C" void *mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" void online__adjustArg0By0xB4(s32, const char *);
extern "C" void free(void *) throw();
static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_006959D8;
    s->p[len] = 0;
    return s->p;
}
extern "C" void MNetwork__setSvoCookie(void *arg0, void *arg1, s32 arg2, void *arg3) {
    Temp t;
    s32 buf[4];
    mHttp__initHandleFromCast(t.h, arg3);
    char *obj = (char *)t.h[0];
    obj += 0x10;
    mHttpHandle__destroy(t.h, 2);
    func_004E83B8(&t.s, obj);
    s32 *p = buf;
    mNetwork__initHandleFromCast(p, arg1);
    char *text = t.s.p;
    s32 length = ((Rep *)text)[-1].len;
    const char *result = D_006959D8;
    s32 selected = *p;
    if (length != 0) {
        text[length] = 0;
        result = t.s.p;
    }
    online__adjustArg0By0xB4(selected, result);
    mNetworkHandle__destroy(p, 2);
    Rep *q = (Rep *)t.s.p - 1;
    if (--q->ref == 0) free(q);
}
