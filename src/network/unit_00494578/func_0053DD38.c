#include "address_session.h"
void func_0053DD38(Session *session, int error, int mode) {
    if (session) {
        if (error == 0) session->owner->step = 2;
        else session->owner->step = 8;
    }
}
