/* Deleting-destructor tail: frees the object when the delete flag is set. */
extern "C" void func_005C1628(void *);

void func_0060EA20(void *self, int flags)
{
    if (flags & 1)
        return func_005C1628(self);
}
