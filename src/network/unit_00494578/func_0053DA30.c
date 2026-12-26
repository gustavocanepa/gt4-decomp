/* compiler: ee-gcc2.96-as2004 */
#include "address_session.h"

/* State 0 of func_0053EFD0. Once `hasAddress` is set, sends the server a packet every 5000 ticks. */
int func_0053DA30(Session *session) {
    AddressRequest packet; unsigned int time; int sent = 0;
    TimeStamp *timer = &session->timer;
    if (session->hasAddress) {
        func_0053A890(timer,&time);
        if (time >= 5001U) {
            packet.unknown3 = 0xd4;
            D_0064B4B0->sendTo(session->socket,session->server,session->serverPort,&packet,4,&sent);
            func_0053A878(timer);
        }
    }
    return 0;
}
