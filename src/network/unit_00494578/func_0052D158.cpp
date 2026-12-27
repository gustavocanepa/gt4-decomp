#include "datagram_socket.h"

/* The library's shared socket and its state; func_0052D1C8 closes it. Names are inferred. */
struct SharedSocket {
    DatagramSocket *socket;
    char pad4[0x104 - 0x4];
    int state;
};
extern SharedSocket D_00867FF8;
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" int func_0052D158(DatagramConfig *config, DatagramSocket **out) {
    int r = 2;
    if (config == 0) return r;
    func_005A48D8(&D_00867FF8, 0, sizeof(SharedSocket));
    r = func_00528BA8(&D_00867FF8.socket, config);
    if (r != 0) return r;
    *out = D_00867FF8.socket;
    return r;
}
