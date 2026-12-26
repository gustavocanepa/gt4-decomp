#include "peer_message.h"
struct Dev { NetSocket *h; char pad4[0x48 - 4]; char *buf; char pad4c[0x5C - 0x4C]; unsigned int cap; };
struct Pair { unsigned char c[2]; };
struct L { PeerAddress a1; Pair pr; unsigned short n; int spc; };
extern "C" void *func_005A4724(char *, const char *, unsigned);

extern "C" int func_00529E30(DatagramSocket *socket, PeerAddressBits a1, int a2, MessageBuffers *iov) {
    Dev *dev = (Dev *)socket;
    L l;
    l.a1.value = a1;
    l.spc = 0;
    if (dev == 0) return 0xD2F2;
    if (isNullPeerAddress(&l.a1) != 0) return 2;
    if (a2 == 0) return 2;
    if (iov == 0 || (unsigned)iov->size == 0 || dev->cap < (unsigned)iov->size) return 2;
    char *buf = dev->buf;
    unsigned short *hdr = (unsigned short *)buf;
    char *a0 = buf + 2;
    hdr[0] = 0x81C3;
    *(unsigned short *)a0 = (unsigned)iov->size & 0x7FF;
    l.pr.c[0] = ((unsigned char *)a0)[0];
    l.pr.c[1] = ((unsigned char *)a0)[1];
    unsigned short v = *(unsigned short *)&l.pr & 0xF800;
    *(unsigned short *)&l.pr = v;
    l.n = (v & 0x6000) ? 4 : 2;
    *(unsigned short *)(a0 + 2) = 0;
    char *dst = buf + l.n + 2;
    for (int i = iov->count - 1; i >= 0; i--) {
        if ((char *)iov->entries[i].data != 0 && iov->entries[i].size != 0) {
            func_005A4724(dst, (char *)iov->entries[i].data, iov->entries[i].size);
            dst += iov->entries[i].size;
        }
    }
    return sendToPeerAddressBits(dev->h, l.a1.value, a2, dev->buf, l.n + (unsigned)iov->size + 2, &l.spc);
}
