#include "address_session.h"

/* func_0053DAC0's callback for func_0053ECE8: passes the result on to the session's own callback. */
extern "C" void func_0053DF70(Session *session, enum SessionResult result, PeerAddress address, int port) {
    if (session) {
        SessionOwner *owner = session->owner;
        owner->step = 0;
        owner->done(session, result, owner->mode, address.value, port, session->context);
        session->owner->done = 0;
        session->context = 0;
    }
}
