#include "address_session.h"
extern "C" void func_0053DE18(Session *session, int error, int mode, int status) {
    SessionOwner *owner;
    if (session != 0) {
        if (error == 0 && status == 2) {
            session->owner->step = 5;
            return;
        }
        owner = session->owner;
        if (owner->small == 0) {
            owner->small = 1;
            owner->step = 3;
            return;
        }
        owner->step = 8;
    }
}
