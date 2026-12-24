/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 35 instructions differ. Not part of the build.
 * VIF1 transfer completion: run the request callback, reset VIF1 (channel 1 DMA, VIF1_STAT, GS BUSDIR)
 * and kick GIF channel 2, written like func_004AB548. The first block has retail's registers; sched1
 * builds the 0x10000105 constant before the chcr load (retail: after the VIF1_STAT address), and the
 * GIF block takes base a2 / value v0 (retail v0 / v1). Profiles, OR/sequence forms, separate GIF
 * variables and register macros (17-27) and a 7-minute permuter run do not close it. */
struct Dma { volatile unsigned int chcr; char pad[0x1c]; volatile unsigned int qwc; };
struct Req { int pad0; void *arg; void (*done)(void *, void *); void *arg2; };
struct Self { char pad[0x44]; struct Req *req; };

#define VIF1_STAT (*(volatile unsigned int *)0x10003c00)
#define GS_BUSDIR (*(volatile unsigned long *)0x12001040)

void func_004AB9C0(struct Self *self) {
    struct Req *r = self->req;
    struct Dma *d;
    unsigned int v;

    if (r->done) r->done(r->arg, r->arg2);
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
