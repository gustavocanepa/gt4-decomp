#include "list_request.h"
int func_0053AA98(TimeStamp *a, TimeStamp *b, TimeStamp *out) {
    int r = 2;
    if (a != 0 && b != 0 && out != 0) {
        unsigned as = a->seconds;
        unsigned bs = b->seconds;
        if (as == bs) {
            if (a->microseconds > b->microseconds) goto zero;
            out->seconds = 0;
            out->microseconds = b->microseconds - a->microseconds;
        } else if (as < bs) {
            if (b->microseconds < a->microseconds) {
                out->seconds = (bs - as) - 1;
                out->microseconds = 1000000 - (a->microseconds - b->microseconds);
            } else {
                out->seconds = bs - as;
                out->microseconds = b->microseconds - a->microseconds;
            }
        } else {
zero:
            out->seconds = 0;
            out->microseconds = 0;
            return 0;
        }
        r = 0;
    }
    return r;
}
