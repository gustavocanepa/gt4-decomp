#include "network_memory.h"
struct Blk { char pad[0x124]; int *p124; int x128; int *p12c; int x130; };
extern "C" long func_0050A440(Blk **out, int n, int m) {
    if (func_00538BF8((void **)out, 0x134) != 0) return -4;
    if (func_00538BF8((void **)&(*out)->p124, n) != 0) {
        func_00538C68((void **)out);
        return -4;
    }
    if (m) {
        if (func_00538BF8((void **)&(*out)->p12c, m) != 0) {
            func_00538C68((void **)(*out)->p124);
            func_00538C68((void **)out);
            return -4;
        }
        return 0;
    }
    return 0;
}
