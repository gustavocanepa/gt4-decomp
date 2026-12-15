/* compiler: ee-gcc2.96-as2004g */
/* NOT MATCHING: 13 of 80 instructions differ. Not part of the build.
 *
 * Sends a typed packet: checks type < 6, sub < 0x100, 0 < size < 0x1FF (0x1F when too long), data
 * and the key (by value, spilled to sp+0), then builds a two-piece I/O vector (the data, then the
 * two-byte {type, sub} header) through an inline add() and hands it to the sender's slot 0x48;
 * nonzero gives 0x25. Every instruction is the right opcode; what is left is register homes in
 * the second add(): retail keeps the size base sp+0x24 in a2 and the constant 2 in a1 (with
 * &hdr in v0) and loads total before count, while here the size base takes a1 and the constant
 * v0. The diary records an 11-off version of this draft that is lost; store orders, the order of
 * the four setup statements, a Piece pointer and every profile were tried (13 or worse). */
typedef unsigned char u8;
struct Pair { int a; int b; };
struct Hdr { u8 type; u8 sub; };
struct Piece { void *data; int size; };
struct Iov { struct Piece v[8]; int total; int count; };
struct Iface { char p[0x70]; int (*isNull)(struct Pair); };
struct Sender { char p[0x48]; int (*send)(void *, struct Pair, int, struct Iov *); };
struct Cfg { char p[0x6C]; int x6C; };
extern struct Iface *D_0064B4B0;
extern struct Sender *D_0064B4BC;
extern struct Cfg *D_0064B47C;
extern void *D_0064B4F4;
static inline void add(struct Iov *iov, void *data, int size) {
    if (iov->count < 8) {
        iov->v[iov->count].data = data;
        iov->v[iov->count].size = size;
        iov->count++;
        iov->total += size;
    }
}
int func_00531F40(void *self, struct Pair key, unsigned int type, unsigned int sub, int size, void *data) {
    struct Hdr hdr;
    struct Iov iov;
    if (type >= 6) return 0x17;
    if (sub >= 0x100) return 0x17;
    if (size <= 0) return 0x17;
    if (size >= 0x1FF) return 0x1F;
    if (data == 0) return 0x17;
    if (D_0064B4B0->isNull(key)) return 0x17;
    iov.count = 0;
    iov.total = 0;
    hdr.type = type;
    hdr.sub = sub;
    add(&iov, data, size);
    add(&iov, &hdr, 2);
    return D_0064B4BC->send(D_0064B4F4, key, D_0064B47C->x6C, &iov) ? 0x25 : 0;
}
