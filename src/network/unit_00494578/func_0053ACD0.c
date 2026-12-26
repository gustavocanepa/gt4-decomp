#include "list_request.h"
int func_0053A878(void *);
int func_0053AA98(TimeStamp *, TimeStamp *, TimeStamp *);
int func_0053ACD0(TimeStamp *since, TimeStamp *difference) {
    TimeStamp now;
    int result = 2;
    if (since != 0 && difference != 0) {
        result = func_0053A878(&now);
        if (result == 0)
            result = func_0053AA98(since, &now, difference);
    }
    return result;
}
