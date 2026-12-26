/* compiler: ee-gcc2.96-as2004 */
#include "datagram_socket.h"

struct Packet { unsigned short flags; char data[4]; };
extern int func_0052AF10(DatagramSocket *, DatagramPeer *);
extern int func_0052B508(DatagramSocket *);
extern int func_0053A860(TimeStamp *);
extern int func_0053A890(void *,unsigned int *);
extern void *func_005A48D8(void *,int,unsigned int);

/* The library's service: sends what each peer has waiting and a keep-alive after 5000 quiet ticks,
 * then the broadcast queue when it is due, and handles what has arrived. Returns 0, 0xD2F2 for a null
 * socket, or the first error. */
int func_0052A3F8(DatagramSocket *socket) {
    struct Packet packet;
    unsigned int elapsed;
    int result = 0xD2F2;
    unsigned int i = 0;
    int out = 0;
    DatagramPeer *p;
    if (socket != 0) {
        p = socket->peers;
        for (; i < socket->peerCount; i++, p++) {
            if (p->state != 0) {
                result = func_0052AF10(socket,p);
                if (result != 0) return result;
            }
            if (p->state == 13) {
                TimeStamp *timer = &p->sent;
                func_0053A890(timer,&elapsed);
                if (elapsed >= 5001) {
                    func_005A48D8(&packet,0,6);
                    packet.flags |= p->id & 0x3FF;
                    D_0064B4B0->sendTo(socket->socket,p->address,p->port,&packet,6,&out);
                    func_0053A878(timer);
                }
            }
        }
        if (socket->broadcast.buffer != 0) {
            TimeStamp *timer = &socket->broadcastSent;
            func_0053A890(timer,&elapsed);
            if (elapsed >= socket->timeout || socket->broadcastNow != 0) {
                result = func_0052B508(socket);
                if (result != 0) return result;
                func_0053A860(timer);
                socket->broadcastNow = 0;
            }
        }
        D_0064B4B0->finish();
        result = func_0052B610(socket);
    }
    return result;
}
