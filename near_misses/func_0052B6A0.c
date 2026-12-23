/* NOT MATCHING: 2 of 267 instructions differ. Not part of the build. */
/* D104: size1/size2 are written by an inline header_size(const unsigned short *flags, unsigned short *size)
 * helper taking both by pointer, which keeps them addressable like the byte-copied header halves; this replaces
 * the rejected *&size1 / *&size2 forms (166 of 267 written plainly). Left: the slot == 0 test temporary takes
 * $v0 where retail has $a2 (oracle: certified by allocation, distance 1). */
struct Addr { int a, b; };
union U16 { unsigned short s; unsigned char b[2]; };
struct W4 { char b[4]; };
struct Slot { char pad0[0x44]; char f44[0x40]; int f84; };
struct Msg { unsigned short flags; unsigned short body[1]; };
struct Ctx { char pad0[0x4C]; struct Msg *msg; };
struct Net { char pad0[0x70]; int (*f70)(struct Addr); };
struct Hooks { char pad0[0x40]; int (*f40)(int, int, int, unsigned char *, unsigned short); };
extern struct Net *D_0064B4B0;
extern struct Hooks *D_0064B710;
extern struct Slot *func_0052CAE0(struct Ctx *, struct Msg *, struct Addr, int);
extern int func_0053A878(void *);
extern int func_0052C4A8(struct Slot *, unsigned short *, int, unsigned short *);
extern int func_0052C3D8(struct Slot *);
extern int func_0052C300(struct Ctx *, unsigned char *, struct Slot *);
extern int func_0052BFC0(struct Ctx *, struct Slot **, struct Msg *, struct Addr, int);
extern int func_0052C9B0(struct Ctx *, unsigned char *, struct Addr, int);
extern int func_0052C428(struct Ctx *, struct Msg *);
extern int func_0052C640(struct Ctx *, unsigned char *, struct Slot *);
extern int func_0052BAD0(struct Ctx *, struct Slot *, struct Msg *, unsigned char *);

static inline void header_size(const unsigned short *flags, unsigned short *size)
{
    if (*flags & 0x6000) *size = 4; else *size = 2;
}

int func_0052B6A0(struct Ctx *c, struct Addr addr, int id, unsigned int len)
{
    unsigned short ext;
    unsigned short a;
    unsigned short k;
    unsigned short e;
    unsigned short size1;
    unsigned short h;
    unsigned short size2;
    struct Slot *slot;
    int raw;
    int extra;
    int status = 0;
    int more = 0;
    struct Msg *msg;
    unsigned int pos;
    unsigned char *p;
    unsigned char *first;
    unsigned char *body;
    unsigned char *data;
    int has;
    int r;
    struct Slot *s;

    slot = 0;
    extra = 0;
    if (D_0064B4B0->f70(addr)) return 2;
    if (!id) return 2;
    msg = c->msg;
    pos = 2;
    slot = func_0052CAE0(c, msg, addr, id);
    if (slot) {
        func_0053A878(slot->f44);
        if (msg->flags & 0x4000) {
            ext = 0;
            r = func_0052C4A8(slot, msg->body, len - 2, &ext);
            if (r) return r;
            pos = ext + 2;
        }
    }
    if (len == pos) return 0;
    if (len - pos < 2) return 0xD2F5;
    first = (unsigned char *)msg + pos;
    ((unsigned char *)&a)[0] = first[0];
    ((unsigned char *)&a)[1] = first[1];
    a &= 0x7FF;
    if (slot) {
        if (msg->flags & 0x1000) {
            r = func_0052C3D8(slot);
            if (r) return r;
        }
        if (msg->flags & 0x2000) {
            r = func_0052C300(c, first, slot);
            if (r) return r;
        }
    }
    if (msg->flags & 0x8000) {
        if (slot == 0) {
            if (msg->flags & 0x800) {
                r = func_0052BFC0(c, &slot, msg, addr, id);
                if (r) return r;
                if (slot) {
                    more = 1;
                    extra = 1;
                }
            } else if ((msg->flags & 0x3FF) == 0x1C3) {
                r = func_0052C9B0(c, first, addr, id);
                if (r) return r;
            }
        } else {
            ((unsigned char *)&k)[0] = first[0];
            ((unsigned char *)&k)[1] = first[1];
            k &= 0xF800;
            if (msg->flags & 0x800) {
                more = 1;
                extra = 1;
            } else if (a == 0) {
                r = func_0052C428(c, msg);
                if (r) return r;
            } else {
                more = 1;
            }
        }
    }
    if (!more) return 0;
    while (pos < len) {
        p = (unsigned char *)msg + pos;
        ((unsigned char *)&e)[0] = p[0];
        ((unsigned char *)&e)[1] = p[1];
        e &= 0xF800;
        header_size(&e, &size1);
        data = body = p + size1;
        ((unsigned char *)&a)[0] = p[0];
        ((unsigned char *)&a)[1] = p[1];
        a &= 0x7FF;
        ((unsigned char *)&k)[0] = p[0];
        ((unsigned char *)&k)[1] = p[1];
        k &= 0xF800;
        ((unsigned char *)&h)[0] = p[0];
        ((unsigned char *)&h)[1] = p[1];
        h &= 0xF800;
        header_size(&h, &size2);
        pos += size2 + a;
        if (k & 0x8000) {
            pos += 4;
            __builtin_memcpy(&raw, body + a, 4);
            has = 1;
        } else {
            raw = 0;
            has = 0;
        }
        if (len < pos) {
            status = 0xD2F5;
            break;
        }
        if (has) {
            if (extra) {
                data = body + 0xC;
                a += 0xFFF4;
            }
            status = 0xD2F5;
            if (D_0064B710->f40(-1, slot->f84, raw, data, a)) break;
        }
        if (extra == 0) status = func_0052C640(c, p, slot);
        else status = func_0052BAD0(c, slot, msg, p);
        if (status) goto done;
    }
done:
    return status;
}
