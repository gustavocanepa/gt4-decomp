/* compiler: ee-gcc2.96-nsa-nosib */
extern char D_00654D40[];
extern void acquireLock(void *);
extern void releaseLock(void *);
extern void func_00577F80(void);
extern int func_0058D4C8(void);

void func_005621C0(void) {
    acquireLock(D_00654D40);
    while (func_0058D4C8() != 0)
        func_00577F80();
    releaseLock(D_00654D40);
}
