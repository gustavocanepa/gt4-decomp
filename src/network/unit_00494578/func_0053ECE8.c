/* compiler: ee-gcc2.96-as2004g */
#include "address_session.h"

void *memset(void *, int, unsigned int);

/* Asks `server` for this host's address: sends the first request and enters the state in which
 * func_0053D7F8 waits for the reply. `finished` runs when that ends. */
int func_0053ECE8(Session *session, PeerAddress server, int serverPort, AddressCallback finished)
{
    AddressRequest request;
    int sent = 0;
    int error;

    if (session == 0)
        return 2;
    if (session->state != SESSION_IDLE)
        return 0xD6DA;
    if (isNullPeerAddress(&server))
        return 2;
    if (finished == 0)
        return 2;
    if (func_0053EF68(session) != 0)
        return 100;
    memset(&session->server, 0, 0x20);
    session->result = SESSION_OK;
    session->server = server;
    session->serverPort = serverPort;
    session->owner->finished = finished;
    request.kind = REQUEST_ADDRESS;
    error = D_0064B4B0->sendTo(session->socket, session->server, serverPort, &request, sizeof(request), &sent);
    if (error != 0 || sent != sizeof(request)) {
        func_0053EFA0(session);
        return error;
    }
    func_0053A878(&session->timer);
    session->requests++;
    session->state = SESSION_WAIT_ADDRESS;
    return 0;
}
