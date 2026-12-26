#include "list_request.h"
int func_0053ACD0(TimeStamp *, TimeStamp *);
int func_0053ABC0(TimeStamp *, unsigned *);
int func_0053A8F8(void *timer, unsigned *elapsed) {
    TimeStamp difference;
    int result = 2;
    if (timer && elapsed) {
        result = func_0053ACD0((TimeStamp *)timer, &difference);
        if (result == 0)
            result = func_0053ABC0(&difference, elapsed);
    }
    return result;
}
