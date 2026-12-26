/* Forward the sector read request and return the completion status. */
extern void func_00548660(void *buffer, unsigned sector, unsigned bytes, int mode);
extern int func_00548718(void);
int func_00548640(void *buffer, unsigned sector, unsigned bytes, int mode) {
    func_00548660(buffer, sector, bytes, mode);
    return func_00548718();
}
