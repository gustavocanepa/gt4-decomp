/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
extern "C" int func_004C0208(void *, int, int, unsigned short *, int);
extern "C" int func_004C0A28(void *, unsigned short **);

extern "C" int func_004C0110(void *a0, int a1, int a2, int a3) {
    unsigned short *tmp;
    int n = a1 & 0xFFFF;
    int total = 0;
    int r = func_004C0A28(a0, &tmp);
    if (r < 0) {
        return -1;
    }
    if (a2 == 1) {
        func_004C0208(a0, n, 1, tmp, r);
    }
    if (a3 > 0) {
        do {
            int x = func_004C0208(a0, n, 2, tmp, r);
            total += x;
            if (x < 0) {
                if (r > 0) {
                    func_004C8C38(a0, tmp);
                }
                return x;
            }
        } while (total < a3);
    }
    if (r > 0) {
        func_004C8C38(a0, tmp);
    }
    return 0;
}
