#include "address_session.h"

int func_00538BF8(void **block, unsigned long size);

/* Allocates the session's owner record if it has none. Returns 0, or 100 when that fails. */
int func_0053EF68(Session *session) {
    if (session->owner == 0 && func_00538BF8((void **)&session->owner, sizeof(SessionOwner)) != 0) return 100;
    return 0;
}
