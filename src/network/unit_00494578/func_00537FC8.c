#include "stream_record.h"
void *memset(void *, int, unsigned int);
int func_00538BF8(int *, unsigned long);

int func_00537FC8(void *ring, unsigned int n, char *arg) {
    ByteStream *q = (ByteStream *)ring;
    if (q == 0)
        return 2;
    if (n == 0)
        return 2;
    memset(q, 0, sizeof(ByteStream));
    if (func_00538BF8((int *)&q->data, n) != 0)
        return 100;
    if (q->data == 0)
        return 100;
    q->target = arg;
    q->capacity = n;
    q->tail = 0;
    q->used = 0;
    q->head = 0;
    return 0;
}
