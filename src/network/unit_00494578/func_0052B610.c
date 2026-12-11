/* Receive pending packets; the connection uses the buffer at offset 0x4C.
 * The connection and API layouts are provisional, shared with the caller's observed fields. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct U64 { u32 lo, hi; } U64;
struct Rec { int state; int pad4; U64 addr; int x10; char pad14[0x38]; char timer[8]; char pad54[0x1A]; u16 id; char pad70[0x42C]; };
struct Obj { int handle; struct Rec *records; char pad8[0x2C]; int active; int pad38; char timer[8]; int flag; char pad48[4]; unsigned char *buffer; u32 count; char pad54[0xC]; u32 timeout; };
struct Api { char pad0[0x20]; int (*send)(int,U64,int,void*,int,int*); char pad24[0x10]; int (*recv)(int,U64*,int*,unsigned char*,int,u32*); char pad38[0x2C]; int (*poll)(void); };

extern struct Api *D_0064B4B0;
extern int func_0052B6A0(struct Obj *, U64, int, u32);

int func_0052B610(struct Obj *obj)
{
    int (*recv)(int, U64 *, int *, unsigned char *, int, u32 *);
    U64 addr;
    int port;
    u32 received = 0;

    do {
        recv = D_0064B4B0->recv;
        received = 0;
        if (recv(obj->handle, &addr, &port, obj->buffer, 0x5AA, &received) == 0) {
            if (received == 0) break;
            if (received >= 2) func_0052B6A0(obj, addr, port, received);
        }
    } while (received != 0);
    return 0;
}
