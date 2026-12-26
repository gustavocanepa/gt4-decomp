#include "list_request.h"
int func_0053ABC0(TimeStamp *, unsigned *);
int func_0053AC78(TimeStamp *);
int func_0053A7D0(unsigned *elapsed) {
    TimeStamp time;
    int result = 2;
    if (elapsed) {
        result = func_0053AC78(&time);
        if (result == 0)
            result = func_0053ABC0(&time, elapsed);
    }
    return result;
}
