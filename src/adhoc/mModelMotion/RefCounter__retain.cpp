/* Handle retain: increments a RefCounter's count with interrupts disabled (Sony's DIntr/EI pair);
   the first reference calls RefCounter__retainWeak. */
struct RefCounter {
    int count;
};

extern "C" int func_005B72A8(void); /* DIntr: disables interrupts, returns whether they were enabled */
extern "C" void RefCounter__retainWeak(RefCounter *p);

extern "C" void RefCounter__retain(RefCounter *p)
{
    int enabled = func_005B72A8();
    int first = p->count == 0;
    p->count = p->count + 1;
    if (enabled)
        __asm__ volatile("ei");
    if (first)
        RefCounter__retainWeak(p);
}
