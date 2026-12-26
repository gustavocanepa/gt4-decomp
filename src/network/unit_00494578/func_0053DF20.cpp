#include "address_session.h"
extern "C" void func_0053DF20(Session *session, int error, int mode) {
    SessionOwner *owner;
    if (session != 0) {
        if (error == 0) session->owner->step = 8;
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
