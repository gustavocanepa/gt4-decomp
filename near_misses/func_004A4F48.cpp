/* compiler: ee-gcc2.96-no-strict-aliasing */
/* D332 (ruling): Entry::image() stores the IMAGE tag in sequential order (data, then reg);
 * the earlier reg-first order gave the same count. */
/* NOT MATCHING: 25 of 93 instructions differ by position. Not part of the build.
 * The compiler starts the address mask during the IMAGE clamp. The original
 * loads it after advancing past IMAGE and swaps the mask and count registers.
 * See also func_004A4DE0 for the same IMAGE sequence on the VIF1 path. */
#include "spr.h"
#include "render_context.h"

typedef unsigned int u32;
typedef unsigned long long u64;

struct Entry {
    u64 data, reg;

    void image(int count, bool last) {
        // IMAGE has no register list. Only the final chunk sets EOP.
        data = (u64)count | (last ? 0x0800000000008000ULL : 0x0800000000000000ULL);
        reg = 0;
    }
};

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
    // The setup helper reads the packed destination from the first word.
    union { Header header; u32 words[4]; } destination;
    destination.words[0] = ((base >> 6) & 0xffff) | (((stride >> 6) & 0xff) << 16)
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
            p->gif.image(chunk, remaining == 0);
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
