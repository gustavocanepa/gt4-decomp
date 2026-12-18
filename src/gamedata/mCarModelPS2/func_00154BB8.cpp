struct Lock { int sema; int depth; int owner; int waiting; };
extern "C" void gamedata__forwardWordAt0x0ToAcquireLock(Lock *l);
extern "C" void gamedata__forwardWordAt0x0ToReleaseLock(Lock *l);
extern "C" void func_005768D8(int sema);

extern "C" void func_00154BB8(Lock *l)
{
    if (l->depth) {
        l->depth--;
    } else {
        l->owner = 0;
        gamedata__forwardWordAt0x0ToAcquireLock(l);
        if (l->waiting) {
            l->waiting = 0;
            func_005768D8(l->sema);
        }
        gamedata__forwardWordAt0x0ToReleaseLock(l);
    }
}
