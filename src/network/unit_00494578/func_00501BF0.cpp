/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "ack_queue.h"
extern "C" void func_00501BF0(char *self, int value) {
    AckQueue *q = (AckQueue *)(self + 0x8800);
    if (q->space()) {
        Ack ack(value);
        IntrLock guard(&q->cs);
        Ack *entry = q->entries + q->write; *entry = ack;
        func_0060F3A0(q, 1);
    }
}
