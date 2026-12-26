#include "ack_queue.h"

extern "C" void func_0060F3A0(AckQueue *arg0, int arg1) {
    unsigned int v0;
    int a2;
    int lt16;
    unsigned int sub;

    v0 = arg0->write;
    a2 = arg0->count;
    v0 = v0 + arg1;
    lt16 = (v0 < 0x10U);
    sub = v0 - 0x10U;
    v0 = lt16 ? v0 : sub;
    a2 = a2 + arg1;
    arg0->count = a2;
    arg0->write = v0;
}
