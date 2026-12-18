extern void releaseLock(int);

void runtime__adjustArg0By0x10ToReleaseLock(int arg0)
{
    releaseLock(arg0 + 0x10);
}
