extern "C" void *race__storeAddress0x687E10At0x0(void);
extern "C" void *func_00438C20(void *arg0);
extern "C" char D_00687CD0[];

extern "C" void *func_00438B80(void *arg0)
{
    race__storeAddress0x687E10At0x0();
    *(void **)arg0 = D_00687CD0;
    return func_00438C20(arg0);
}
