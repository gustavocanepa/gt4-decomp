#include "types.h"
#include "peer_message.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_005220D8(void *);                      /* extern */
s32 func_005220F8(NetSocket *);                                /* extern */
s32 func_00522AA0(s32);                         /* extern */



void func_00520E60(NetSocket *arg0) {
    if (func_005220F8(arg0) == 0) {
        return;
    }
    func_00522AA0(arg0->handle);
    arg0->used = 0;
    arg0->word0 = 0;
    func_005220D8(arg0);
}
