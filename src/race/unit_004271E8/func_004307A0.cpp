/* Deleting-destructor tail: frees the object when the delete flag is set. */
extern "C" void func_005C1628(void *);

void func_004307A0(void *self, int flags)
{
    if (flags & 1)
        return func_005C1628(self);
}
