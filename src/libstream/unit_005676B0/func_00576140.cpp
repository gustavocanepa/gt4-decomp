/* Leaves a nested interrupt-disabled section: the counterpart of func_00576100; the outermost
   leave re-enables interrupts if they were enabled when the section was entered. */
#include "ack_queue.h"

extern "C" void func_00576140(IntrSection *arg0)
{
    if (--arg0->depth == 0 && arg0->enabled)
        __asm__ volatile("ei");
}
