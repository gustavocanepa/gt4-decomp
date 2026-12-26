#include "address_session.h"
extern "C" void func_0053DED0(Session *session, int error, int mode, unsigned count) {
    if (session != 0) {
        if (error == 0) session->owner->step = 7;
        else {
            SessionOwner *owner = session->owner;
            if (owner->small == 0) {
                owner->small = 1;
                owner->step = 3;
                return;
            }
            owner->step = 8;
        }
    }
}
