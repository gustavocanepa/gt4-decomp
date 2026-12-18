extern void acquireLock(int);

void race__adjustArg0By0x10ToAcquireLock(int arg0)
{
    acquireLock(arg0 + 0x10);
}
