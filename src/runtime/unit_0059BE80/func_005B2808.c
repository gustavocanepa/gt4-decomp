/* compiler: ee-gcc2.9-as296 */
/* Same partial layout as func_005B28F0, which clears it and registers it as the argument of the
 * interrupt handler func_005B28A8. */
#include "file_io_callback.h"
extern int D_0065833C;

extern int func_005B27C8(int);
extern void func_005B27F8(void);
extern int func_005B28F0(void);
extern int func_005B72A8(void);
extern int func_005B72F8(void);

/* Install the file-I/O completion callback and its argument, with interrupts disabled, and return
 * the previous callback. The caller's gp is kept too: func_005B28A8 loads it before the call.
 * Initializes the file-I/O client first if that has not been done. */
FileIOCallback func_005B2808(FileIOCallback callback, void *argument)
{
    FileIOCallbackState *state = &D_00889A40;
    FileIOCallback previous;
    int interruptsEnabled;

    func_005B27C8(0x1B);
    if (D_0065833C == 0)
        func_005B28F0();
    interruptsEnabled = func_005B72A8();
    previous = state->callback;
    state->argument = argument;
    state->callback = callback;
    __asm__ volatile("sw $gp, %0" : "=m"(D_00889A80));
    if (interruptsEnabled)
        func_005B72F8();
    func_005B27F8();
    return previous;
}
