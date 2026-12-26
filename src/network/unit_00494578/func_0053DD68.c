#include "address_session.h"
void func_0053DD68(Session *session, int error, int mode) {
    SessionOwner *owner;
    if (session != 0) {
        if (error == 0) {
            if (mode & 0x1000) {
                session->owner->step = 3;
                return;
            }
            if (mode & 0x800) {
                owner = session->owner;
                owner->small = 1;
                owner->step = 3;
                return;
            }
        }
        session->owner->step = 8;
    }
}
