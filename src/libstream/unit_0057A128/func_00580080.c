/* compiler: ee-gcc2.9-991111 */
/* Start the stream callback thread (func_0057FFB0) on the given stack at the given priority; if it
   is already running, only change its priority. Returns 1 when the thread was created. */
struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
};
extern struct ThreadParam D_00874D98;
extern int D_00655ED4;
extern char D_006CDFC8[];
extern void func_0057FFB0(void *);
extern int func_005ADAA0(struct ThreadParam *);
extern int func_005AEDE0(int, void *);
extern int func_005ADB30(int, int);

int func_00580080(int prio, void *stack, int stackSize)
{
    int ret = 1;

    if (D_00655ED4 == 0) {
        D_00874D98.stackSize = stackSize;
        D_00874D98.entry = func_0057FFB0;
        D_00874D98.stack = stack;
        D_00874D98.initPriority = prio;
        D_00874D98.option = (unsigned int)D_006CDFC8;
        D_00874D98.gpReg = 0;
        D_00655ED4 = func_005ADAA0(&D_00874D98);
        func_005AEDE0(D_00655ED4, 0);
    } else {
        func_005ADB30(D_00655ED4, prio);
        ret = 0;
    }
    return ret;
}
