#ifndef EE_HARDWARE_H
#define EE_HARDWARE_H

/* Two hardware operations of the EE that C cannot express, each one asm statement holding the
 * original instruction sequence. The names are descriptive; the original spelling is unknown.
 * tools/asm_policy.py accepts each helper only at the addresses config/asm_hardware.txt lists. */

/* Waits until the DMAC condition is true: 0x562A0C in func_00562820, 0x568490 in func_00568248
 * (the only two bc0f in the code segment).
 *
 *     nop x5; bc0f (back to the first nop); nop (delay slot); nop
 *
 * bc0f branches while the condition signal CPCOND0 is false. The DMAC raises the signal when every
 * channel selected in D_PCR has its bit set in D_STAT. func_005627D0 selects a channel and clears
 * its D_STAT bit: channel 8 or 9 in func_00562820, channel 3 through func_0054D638 for
 * func_00568248. The loop has no timeout.
 * The five nops and the branch make a loop of six instructions, the minimum this toolchain also
 * keeps for short C loops (it pads the IPU wait in func_00568248 in the same way).
 * It uses no register and touches no memory. The callers order their register writes with volatile
 * accesses and sync. */
static __inline__ void WaitDmacCondition(void)
{
    __asm__ volatile(".set noreorder\n"
                     "1: nop\n"
                     "nop\n"
                     "nop\n"
                     "nop\n"
                     "nop\n"
                     "bc0f 1b\n"
                     "nop\n"
                     "nop\n"
                     ".set reorder");
}

/* Stops the performance counters, clears both and starts them with a new control word:
 * 0x4A05B4..0x4A05CB in func_004A03C0.
 *
 *     mtps $zero; sync.p; mtpc $zero, 0; mtpc $zero, 1; mtps control; sync.p
 *
 * The counters are cleared while stopped, and sync.p makes each control write take effect before
 * the next instruction. It reads one general register and touches no memory.
 * That the original wrote this as one statement is inferred: written as separate statements the
 * registers around it differ. */
static __inline__ void StartPerformanceCounters(unsigned int control)
{
    __asm__ volatile("mtps $0, 0\n"
                     "sync.p\n"
                     "mtpc $0, 0\n"
                     "mtpc $0, 1\n"
                     "mtps %0, 0\n"
                     "sync.p"
                     : : "r"(control));
}

#endif
