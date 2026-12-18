extern void pglSyncV(void);

void mUpdateContext__Sync(void)
{
    pglSyncV();
}
