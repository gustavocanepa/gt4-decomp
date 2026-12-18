extern "C" void *race__storeAddress0x687E10At0x0(void);
extern "C" void *func_00439840(void *arg0);
extern "C" char D_00687D90[];

extern "C" void *func_004397A0(void *arg0)
{
    race__storeAddress0x687E10At0x0();
    *(void **)arg0 = D_00687D90;
    return func_00439840(arg0);
}
