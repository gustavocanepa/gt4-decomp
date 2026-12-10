/* Interrupt handler: signal the semaphore at most twice while enabled, then ExitHandler(). */
#include "ee_kernel.h"
extern volatile int D_0064C3F0;
extern int D_0064C3F4;
extern int D_0064C3F8;
extern void func_00578480(int sema);

int func_0054A1D8(void) {
    if (D_0064C3F0) {
        int n = D_0064C3F4;
        if (n < 2) {
            D_0064C3F4 = n + 1;
            func_00578480(D_0064C3F8);
        }
    }
    ExitHandler();
    return 0;
}
