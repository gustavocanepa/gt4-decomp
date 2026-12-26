#include "peer_message.h"

extern int D_0064B4E4, D_0064B4E8, D_0064B4F0, D_0064B4F8, D_0064B4FC;
extern char D_0086A848[];
extern "C" void func_00536B70(DatagramSocket *, PeerAddress, int, unsigned char *, int, void *);
extern "C" void func_00536BE0(DatagramSocket *, DatagramPeer *, int, int, void *);
extern "C" void func_00536C10(DatagramSocket *, DatagramPeer *, unsigned char *, unsigned short, int, void *);
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" int func_00532D98() {
    if (D_0064B4F0 == 0) {
        DatagramConfig cfg;
        func_005A48D8(&cfg, 0, 0x34);
        cfg.port = D_0064B47C->messagePort;
        cfg.peerCount = 0x40;
        cfg.maxSize = 0x200;
        cfg.queueSizes[0] = D_0064B4E4;
        cfg.queueSizes[1] = D_0064B4E8;
        cfg.timeout = 30;
        cfg.word18 = D_0064B47C->word70;
        cfg.broadcast = D_0064B4F8;
        cfg.onDatagram = func_00536B70;
        cfg.onEvent = func_00536BE0;
        cfg.onData = func_00536C10;
        if (D_0064B4FC) cfg.key = D_0086A848;
        else cfg.key = 0;
        if (D_0064B4BC->open(&cfg, &D_0064B4F4) != 0) return 0x25;
        D_0064B4F0 = 1;
    }
    return 0;
}
