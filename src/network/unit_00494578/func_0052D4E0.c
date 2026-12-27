#include "datagram_socket.h"
#include "network_memory.h"
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void *func_005A48D8(void *, int, unsigned int);    /* extern */

void func_0052D4E0(MessageQueue *arg0) {
    if ((arg0 != NULL) && (arg0->buffer != 0) && (arg0->head != 0) && (arg0->size != 0)) {
        func_00538C68(&arg0->buffer);
        func_005A48D8(arg0, 0, 0x18);
    }
}
