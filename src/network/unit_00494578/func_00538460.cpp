#include "stream_record.h"
extern "C" int func_005380B8(void *) throw();
extern "C" int func_00538228(void *, const char *, unsigned) throw();
extern "C" int func_00538338(char *, void *, unsigned) throw();
extern "C" int func_00538530(long, unsigned *) throw();
extern "C" int func_00538460(void *handle, int mode, char *buf) {
    unsigned size = 0;
    int result = 2;
    ByteStream *s = (ByteStream *)handle;
    if (s && (mode == 0 || buf)) {
        if (s->head) {
            result = func_00538530((long)(int)s, &size);
            if (result) return result;
            if (size == 0) {
                s->head = 0;
                s->tail = 0;
            } else {
                result = 0;
                if (mode == 1) {
                result = func_00538338(buf, s, size);
                if (result) return result;
                result = func_005380B8(s);
                if (result) return result;
                result = func_00538228(s, buf, size);
                if (result) return result;
                }
            }
        }
        result = 0;
    }
    return result;
}
