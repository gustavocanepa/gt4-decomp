/* compiler: ee-gcc2.9-as296 */
#include "ee_kernel.h"

typedef void (*CdCallback)(int);

extern int D_00655ED0;                    /* debug print level */
extern volatile int D_00655ED4;           /* this thread's id, 0 when it is not running */
extern volatile int D_00655EE0;           /* semaphore that wakes this thread */
extern volatile int D_00655EF4;           /* set while a callback is pending */
extern volatile int D_00655F20;           /* command that finished; -1 asks the thread to exit */
extern volatile int D_00655F24;           /* sceCdCbfunc_num: command passed to the callback */
extern CdCallback D_00874D80;             /* sceCdCbfunc */
extern void *D_00874D84;                  /* gp of the module that installed D_00874D80 */
extern volatile int D_00874D94;
extern char D_006CDFA0[];

extern int func_005ADCE0(int);
extern void func_005ADAE0(void);
extern void func_005B0750(const char *, ...);

/* libcdvd's "SceCdCallbackThread", started by func_00580080. Each time func_0057FF10 signals the
 * semaphore it runs the callback installed by func_0057FEA8 under the gp of the module that
 * installed it, then restores this thread's gp. func_005802C0 stores -1 to end the thread. It never
 * returns. The two sceCdCb names come from the debug message; the other descriptions are inferred. */
void func_0057FFB0(void *arg)
{
    CdCallback callback;
    void *gp;

    for (;;) {
        func_005ADCE0(D_00655EE0);
        if (D_00655F20 == -1) {
            D_00655EF4 = 0;
            D_00655F20 = 0;
            D_00655ED4 = 0;
            D_00874D94 = 0;
            func_005ADAE0();
        }
        if (D_00655ED0 > 0)
            func_005B0750(D_006CDFA0, D_00874D80, D_00655F24);
        callback = D_00874D80;
        if (callback != 0 && D_00655F24 != 0) {
            gp = GetGp();
            __asm__ volatile("lw $gp, %0" : : "m"(D_00874D84) : "memory");
            callback(D_00655F24);
            __asm__ volatile("move $gp, %0" : : "r"(gp) : "memory");
        }
        D_00655EF4 = 0;
    }
}
