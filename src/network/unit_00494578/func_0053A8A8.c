/* Gives the whole seconds since a time stamp. Returns 0, or 2 for a null argument. */
#include "types.h"
#include "list_request.h"

s32 func_0053ACD0(TimeStamp *since, TimeStamp *difference);
s32 func_0053AB70(TimeStamp *time, u32 *seconds);

s32 func_0053A8A8(TimeStamp *since, u32 *seconds) {
    TimeStamp difference;
    s32 result;

    result = 2;
    if ((since != 0) && (seconds != 0)) {
        result = func_0053ACD0(since, &difference);
        if (result == 0) {
            result = func_0053AB70(&difference, seconds);
        }
    }
    return result;
}
