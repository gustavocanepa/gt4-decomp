/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 2 of 21 instructions differ (one swapped pair). Not part of the build.
 * The address of D_00874D8C is formed after the $gp save; the original forms it before. Each
 * gp move is its own asm statement here, and no asm statement can be scheduled past another. */
#include "ee_kernel.h"

typedef void (*Handler)(int);

extern Handler D_00874D88;
extern void *D_00874D8C;
extern int D_00874D90;
extern int D_00655EE4;

/* Interrupt callback registered by func_00580438: when a user handler is installed (D_00874D88)
 * and the stream is not busy (D_00655EE4), call it with its argument (D_00874D90) under the
 * handler module's own $gp (D_00874D8C), then restore ours. */
void func_005803E0(void)
{
    Handler handler = D_00874D88;

    if (handler != 0 && D_00655EE4 == 0) {
        void *gp = GetGp();
        __asm__ volatile("lw $gp, %0" : : "m"(D_00874D8C));
        handler(D_00874D90);
        __asm__ volatile("move $gp, %0" : : "r"(gp));
    }
}
