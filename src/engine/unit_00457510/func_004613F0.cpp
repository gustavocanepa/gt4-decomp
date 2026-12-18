extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void GTSOUNDINSTRUMENTJAM__structor_0(int v);
extern "C" char D_008468E8[];
extern "C" int D_008468D0;

extern "C" void func_004613F0(int v)
{
    acquireLock(D_008468E8);
    if (v != D_008468D0)
        GTSOUNDINSTRUMENTJAM__structor_0(v);
    releaseLock(D_008468E8);
}
