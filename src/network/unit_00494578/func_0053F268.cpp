#include "types.h"

#include "address_session.h"

extern "C" s32 func_0053F268(Session *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 2;
    if (arg0 != 0) {
        arg0->word48 = arg1;
        var_v0 = 0;
    }
    return var_v0;
}
