/* Handle release: decrements a RefCounter's count with interrupts disabled (Sony's DIntr/EI pair);
   the last release calls RefCounter__finalRelease. */
struct RefCounter {
    int count;
};

extern "C" int func_005B72A8(void); /* DIntr: disables interrupts, returns whether they were enabled */
extern "C" void RefCounter__finalRelease(RefCounter *p);

extern "C" void RefCounter__release(RefCounter *p)
{
    int enabled = func_005B72A8();
    int last = --p->count == 0;
    if (enabled)
        __asm__ volatile("ei");
    if (last)
        RefCounter__finalRelease(p);
}
