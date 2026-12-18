extern "C" void *race__storeAddress0x687E10At0x0(void);
extern "C" void *func_00438FD8(void *arg0);
extern "C" char D_00687D10[];

extern "C" void *func_00438F38(void *arg0)
{
    race__storeAddress0x687E10At0x0();
    *(void **)arg0 = D_00687D10;
    return func_00438FD8(arg0);
}
