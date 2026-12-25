/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Queues a host-to-local image upload on the GIF chain, which is reserved downwards from the
 * scratchpad's bufferTop. func_004A4CF0 writes the transfer setup after a CNT tag and returns
 * the number of quadwords to send (0: nothing queued). The pixels at 'source' are then sent by
 * reference in chunks of at most 0x7FF8 quadwords: each gets an IMAGE GIF tag, a REF DMA tag that
 * points at the caller's buffer, and a NEXT tag whose address is left for the next writer. A
 * further chunk starts a new CNT block. The total is added to the GIF upload counter.
 * func_004A4DE0 is the VIF1 path. */
#include "spr.h"
#include "render_context.h"

typedef unsigned int u32;
typedef unsigned long long u64;

struct Entry { u64 data, reg; };

/* Register-first GIF packet write idiom used by func_004ABB88 and func_004A6140.
 * func_004A4CF0 defines the equivalent macro but does not call it. */
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); (dst)->reg = reg; (dst)->data = data; } while (0)
struct Header { u32 base:24, psm:8; };
extern "C" int func_004A4CF0(Entry *, Header *, int x, int y, int width, int height);

struct DmaTag {
    u32 control, address;

    void reference(u32 source, int count) {
        control = 0x30000000 | count;
        address = source & 0x0fffffff;
    }
};

union Packet {
    DmaTag dma;
    Entry gif;
};

// Resolve the previous NEXT before writing this block's CNT.
static inline void startBlock(RenderContext *context, Packet *p, int count) {
    *context->chainLink = (u32)p & 0x0fffffff;
    p->dma.control = 0x10000000 | count;
}

// Queue a host-to-local transfer. The DMA chain references the caller's
// pixels directly, so the buffer must remain valid until DMA completes.
extern "C" void func_004A4F48(u32 base, int format, int stride, int x, int y,
                              int width, int height, u32 source) {
    RenderContext *context = (RenderContext *)spr_base();
    // The setup helper reads the packed destination as one word.
    union { Header header; u32 word; } destination;
    destination.word = ((base >> 6) & 0xffff) | (((stride >> 6) & 0xff) << 16)
                     | ((u32)format << 24);
    // Reserve CNT, five setup entries, IMAGE, REF and NEXT at the GIF end.
    Packet *p = (Packet *)context->bufferTop - 9;
    int remaining = func_004A4CF0(&p[1].gif, &destination.header, x, y, width, height);
    if (remaining) {
        context->bufferTop = (u32 *)p;
        context->gifUploadQuadwords += remaining;
        startBlock(context, p, 6);
        p += 6;
        do {
            int chunk = remaining <= 0x7ff8 ? remaining : 0x7ff8;
            remaining -= chunk;
            // IMAGE has no register list. Only the last chunk sets EOP.
            SET64(&p->gif, (u64)chunk | (remaining == 0 ? 0x0800000000008000ULL : 0x0800000000000000ULL), 0);
            ++p;
            p->dma.reference(source, chunk);
            ++p;

            // The last NEXT stays open for the next writer to patch.
            p->dma.control = 0x20000000;
            context->chainLink = &p->dma.address;
            if (remaining) {
                source += chunk * 16;
                // A continuation only needs CNT, IMAGE, REF and NEXT.
                context->bufferTop -= 16;  // four 16-byte packets in u32 units
                p = (Packet *)context->bufferTop;
                startBlock(context, p, 1);
                ++p;
            }
        } while (remaining);
    }
}
