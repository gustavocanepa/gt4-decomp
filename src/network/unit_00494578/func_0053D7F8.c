/* compiler: ee-gcc2.96-as2004g */
#include "address_session.h"

/* State 10 of the session dispatcher func_0053EFD0, which func_0053ECE8 enters after sending the
 * first request: waits for the server's reply. A reply from the right server holds this session's
 * address and port as the server sees them; they are stored, the timer is restarted and the owner's
 * callback runs. Data from anyone else returns 0xD6DF. While waiting, the request is sent again
 * every 800 ticks, up to five times; a send error or one more timeout ends the session through the
 * same callback. All names are inferred. */

enum { MAX_REQUESTS = 5, REPLY_TIMEOUT = 800, REPLY_SIZE = 6 };

struct AddressReply { unsigned int address; unsigned short port; };

/* The reply's port is big-endian. */
static inline void readPort(const unsigned short *data, unsigned short *port)
{
    *port = (*data << 8) | (*data >> 8);
}

static inline void finish(Session *session)
{
    session->state = SESSION_IDLE;
    session->owner->finished(session, session->result, session->address, session->port);
    func_0053EFA0(session);
}

int func_0053D7F8(Session *session)
{
    struct AddressReply reply;
    PeerAddress from;
    int fromPort;
    unsigned int received = 0;
    /* The original stores this zero; every path overwrites it before reading. */
    unsigned short port = 0;
    unsigned int elapsed;
    int sent;
    int status = 0;
    int error;

    if (D_0064B4B0->receiveFrom(session->socket, &from, &fromPort, &reply, REPLY_SIZE, &received) == 0
        && received == REPLY_SIZE) {
        if (isSamePeerAddress(&session->server, &from) && fromPort == session->serverPort) {
            readPort(&reply.port, &port);
            session->address.words[0] = reply.address;
            session->hasAddress = 1;
            session->result = SESSION_OK;
            session->port = port;
            func_0053A878(&session->timer);
            finish(session);
        } else {
            status = SESSION_WRONG_SENDER;
        }
    }
    if (session->state != SESSION_IDLE) {
        func_0053A890(&session->timer, &elapsed);
        if (elapsed > REPLY_TIMEOUT) {
            if (session->requests < MAX_REQUESTS) {
                AddressRequest request;
                sent = 0;
                request.kind = REQUEST_ADDRESS;
                error = D_0064B4B0->sendTo(session->socket, session->server, session->serverPort,
                                           &request, sizeof(request), &sent);
                if (error == 0 && sent == sizeof(request)) {
                    func_0053A878(&session->timer);
                    session->requests++;
                } else {
                    session->result = error;
                    finish(session);
                }
            } else {
                session->result = SESSION_TIMEOUT;
                finish(session);
            }
        }
    }
    return status;
}
