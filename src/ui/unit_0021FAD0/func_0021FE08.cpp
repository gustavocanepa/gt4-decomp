/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Obj {
    char pad0[0xF0];
    char *str;
    char pad1[0x114 - 0xF4];
    s32 h;
};

extern Rep D_00659FA8;
extern char D_00698000[];
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" void * func_005C2630(void *, s32, s32, const char *, s32);
extern "C" void RefHandle__initRetained_0021D7F8(void *, s32 *) throw();
extern "C" void RefHandle__destroy_0021D828(void *, s32) throw();
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(char *p) {
    Rep *q = (Rep *)(p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void func_0021FE08(Obj *self) {
    char *buf[4];
    s32 zero;
    s32 *h = &self->h;
    zero = 0;
    RefHandle__initRetained_0021D7F8(buf, &zero);
    if (h != (s32 *)buf) {
        s32 newVal = ((s32 *)buf)[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        s32 oldVal = *h;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *h = newVal;
    }
    RefHandle__destroy_0021D828(buf, 2);
    char **dst = &self->str;
    char **p = buf;
    const char *s = D_00698000;
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        *p = d;
    }
    func_005C2630(p, 0, -1, s, func_0057F260(s));
    if (buf != dst) {
        str_release(*dst);
        {
            Rep *r = (Rep *)(buf[0] - 0x10);
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            *dst = d;
        }
    }
    str_release(buf[0]);
}
