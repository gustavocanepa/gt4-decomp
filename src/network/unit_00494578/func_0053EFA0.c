#include "address_session.h"

int func_00538C68(void **block);

/* Frees the session's owner record. */
int func_0053EFA0(Session *session) {
    func_00538C68((void **)&session->owner);
    session->owner = 0;
    return 0;
}
