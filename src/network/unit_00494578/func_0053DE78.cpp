#include "address_session.h"
extern "C" void func_0053DE78(Session *session, int error, int mode, PeerAddressBits address) {
    SessionOwner *owner;
    PeerAddressBits local = address;
    (void)mode;
    (void)&local;
    if (session != 0) {
        if (error == 0) session->owner->step = 6;
        else {
            owner = session->owner;
            if (owner->small == 0) {
                owner->small = 1;
                owner->step = 3;
                return;
            }
            owner->step = 8;
        }
    }
}
