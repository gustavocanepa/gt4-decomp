#include "sync_session.h"
extern "C" void func_005A6AB0(void *, void *, int) throw();
extern "C" int func_00537150(SyncSession *arg0, int arg1, int arg2, void *arg3) {
    if (arg0 == 0) return -1;
    func_005A6AB0((char *)arg0 + 0x114, arg3, 0x10);
    return 0x10;
}
