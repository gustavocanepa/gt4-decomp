#include "specdb_key.h"

extern "C" int func_00448B48(long i, int b);

extern "C" int func_00448AD0(int a, int b) {
    SpecDbKey i = func_00447BB8((const char *)a);
    if (i == -1) {
        i = func_00447C28((const char *)a);
        if (i == -1)
            return 0;
    }
    return func_00448B48(i, b);
}
