/* compiler: ee-gcc2.96-nogcse */
#include "address_session.h"

extern int D_0064C114, D_0064C118, D_0064C11C, D_0064C120;
extern int D_0064C124, D_0064C128, D_0064C12C, D_0064C130;

extern "C" {
int func_0053DA30(Session *) throw();
int func_0053BF40(Session *, int *) throw();
int func_0053C590(Session *) throw();
int func_0053C6D0(Session *) throw();
int func_0053C880(Session *) throw();
int func_0053CBA8(Session *) throw();
int func_0053CE50(Session *) throw();
int func_0053D370(Session *) throw();
int func_0053D450(Session *) throw();
int func_0053D6F8(Session *) throw();
int func_0053D7F8(Session *) throw();
int func_0053DAC0(Session *) throw();
}
extern "C" int func_0053EFD0(Session *self) {
    int err = 0;
    if (!self) return 2;
    switch (self->state) {
    case SESSION_IDLE: err = func_0053DA30(self); break;
    case 1:
        if (D_0064C114 == 0) {
            int status = 0;
            err = func_0053BF40(self, &status);
            if (err != 0 || status != 0) {
                D_0064C124 = err;
                D_0064C114 = 1;
                D_0064B4B0->release(self->owner->socket);
                self->owner->socket = 0;
                self->owner->ended1(self, err, self->owner->mode);
                SessionOwner *owner = self->owner;
                self->state = SESSION_IDLE;
                owner->ended1 = 0;
            }
        } else {
            self->owner->ended1(self, D_0064C124, self->owner->mode);
            SessionOwner *owner = self->owner;
            self->state = SESSION_IDLE;
            owner->ended1 = 0;
        }
        break;
    case 2:
        if (D_0064C118 == 0) err = func_0053C590(self);
        else {
            self->owner->ended2(self, D_0064C128, self->owner->mode);
            SessionOwner *owner = self->owner;
            self->state = SESSION_IDLE;
            owner->ended2 = 0;
        }
        break;
    case 3: {
        SessionOwner *owner = self->owner;
        int flags;
        if ((owner->mode & 0x1000) && D_0064C11C == 0) {
            err = func_0053C6D0(self); break;
        }
        if ((owner->mode & 0x800) && D_0064C120 == 0) {
            err = func_0053C6D0(self); break;
        }
        flags = owner->mode;
        if (flags & 0x1000) owner->ended3(self, D_0064C12C, flags);
        else owner->ended3(self, D_0064C130, flags);
        self->state = SESSION_IDLE;
        self->owner->ended3 = 0;
        break;
    }
    case 4: err = func_0053C880(self); break;
    case 5: err = func_0053CBA8(self); break;
    case 6: err = func_0053CE50(self); break;
    case 7: err = func_0053D370(self); break;
    case 8: err = func_0053D450(self); break;
    case 9: err = func_0053D6F8(self); break;
    case SESSION_WAIT_ADDRESS: err = func_0053D7F8(self); break;
    }
    if (err == 0 && self->owner) err = func_0053DAC0(self);
    return err;
}
