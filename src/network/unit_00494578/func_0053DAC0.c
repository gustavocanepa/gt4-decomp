/* compiler: ee-gcc2.96-as2004 */
#include "address_session.h"

void func_0053DD68(Session *, int, int);
void func_0053DDC8(Session *, int, int);
void func_0053DE18(Session *, int, int, int);
void func_0053DE78(Session *, int, int, PeerAddressBits);
void func_0053DED0(Session *, int, int, unsigned);
void func_0053DF20(Session *, int, int);
int func_0053E380(Session *self, RequestCallback cb);
int func_0053E588(Session *self, int size, RequestCallback cb);
int func_0053E810(Session *self, int size, StatusCallback cb);
int func_0053E8D0(Session *self, int size, ExternalAddressCallback cb);
int func_0053E990(Session *self, int size, MappingCountCallback cb);
int func_0053EA50(Session *self, int size, int arg, RequestCallback cb);

int func_0053DAC0(Session *self) {
    int err = 0;
    switch (self->owner->step) {
    case 0:
    case 1:
        break;
    case 2:
        err = func_0053E380(self, func_0053DD68);
        if (err == 0) self->owner->step = 1;
        else self->owner->step = 8;
        break;
    case 3:
        if (self->owner->small == 0) err = func_0053E588(self, 0x1000, func_0053DDC8);
        else err = func_0053E588(self, 0x800, func_0053DDC8);
        if (err == 0) self->owner->step = 1;
        else self->owner->step = 8;
        break;
    case 4:
        if (self->owner->small == 0) err = func_0053E810(self, 0x1000, func_0053DE18);
        else err = func_0053E810(self, 0x800, func_0053DE18);
        if (err == 0) self->owner->step = 1;
        else self->owner->step = 8;
        break;
    case 5:
        if (self->owner->small == 0) err = func_0053E8D0(self, 0x1000, func_0053DE78);
        else err = func_0053E8D0(self, 0x800, func_0053DE78);
        if (err == 0) self->owner->step = 1;
        else self->owner->step = 8;
        break;
    case 6:
        if (self->owner->small == 0) err = func_0053E990(self, 0x1000, func_0053DED0);
        else err = func_0053E990(self, 0x800, func_0053DED0);
        if (err != 0) self->owner->step = 8;
        else self->owner->step = 1;
        break;
    case 7:
        if (self->owner->small == 0) err = func_0053EA50(self, 0x1000, self->port, func_0053DF20);
        else err = func_0053EA50(self, 0x800, self->port, func_0053DF20);
        if (err != 0) {
            SessionOwner *c = self->owner;
            if (c->retried == 0) {
                c->step = 6;
                c->retried = 1;
            } else {
                c->step = 8;
            }
        } else {
            self->owner->step = 1;
        }
        break;
    case 8:
        err = func_0053ECE8(self, self->server, self->serverPort, func_0053DF70);
        if (err == 0) {
            self->owner->step = 1;
        } else {
            if (self->owner != 0) self->owner->step = 0;
        }
        break;
    }
    return err;
}
