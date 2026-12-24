/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 35 instructions differ (reported by contributor). Not part of the build. */
/* Ends a readback: calls the request's completion callback if it has one, switches the GS bus back to
   its normal direction, restarts VIF1 DMA in chain mode and restarts the GIF channel. Names are
   inferred. */
struct Channel { signed char done, busy; void *head; int sema; };
struct Request { int pad0; void *arg; void (*done)(void *, int); int size; };
struct State {
    char pad0[0x15];
    signed char x15, x16, x17, x18;
    struct Channel chan[3];
    int pad40;
    struct Request *request;
};
struct Dma { volatile unsigned int chcr; char pad[0x1c]; volatile unsigned int qwc; };
#define VIF1_STAT (*(volatile unsigned int *)0x10003c00)
#define GS_BUSDIR (*(volatile unsigned long *)0x12001040)
void func_004AB9C0(volatile struct State *s) {
    struct Request *r = s->request;
    struct Dma *d;
    unsigned int v;
    if (r->done) r->done(r->arg, r->size);
    d = (struct Dma *)0x10009000;
    v = d->chcr;
    GS_BUSDIR = 0;
    VIF1_STAT = 0;
    d->qwc = 0;
    d->chcr = (v & 0xfef0) | 0x10000105;
    __asm__ volatile("sync");
    d = (struct Dma *)0x1000a000;
    v = d->chcr;
    d->qwc = 0;
    d->chcr = v | 0x100;
    __asm__ volatile("sync");
}
