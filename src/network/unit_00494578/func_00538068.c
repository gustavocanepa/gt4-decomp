/* compiler: ee-gcc2.96-nosched1 */
#include "stream_record.h"
int func_00538C68(int *);
int func_00538068(void *ring) {
    ByteStream *s = (ByteStream *)ring;
    int result = 2;
    if (s != 0) {
        if (s->data != 0)
            func_00538C68((int *)&s->data);
        s->used = 0;
        result = 0;
        s->head = 0;
        s->tail = 0;
        s->capacity = 0;
    }
    return result;
}
