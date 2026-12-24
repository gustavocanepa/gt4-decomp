/* compiler: ee-gcc2.96-no-strict-aliasing */
/* D332 (ruling): Entry::image() stores the IMAGE tag in sequential order (data, then reg);
 * the earlier reg-first order gave the same count. */
/* NOT MATCHING: 13 of 89 instructions differ by position. Not part of the build.
 * The inline IMAGE writer and direct stores give the same result. The compiler
 * issues the zero store and source mask early. The SET64 wrapper in PR #141
 * constrained scheduling, but its use in the original source is unproven. */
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
    u32 control, address, vif, direct;

    void reference(u32 source, int count) {
        control = 0x30000000 | count;
        address = source & 0x0fffffff;
        direct = 0x51000000 | count;
        vif = 0;
    }
};

union Packet {
    DmaTag dma;
    Entry gif;
};

// Queue a host-to-local transfer. The DMA chain references the caller's
// pixels directly, so the buffer must remain valid until DMA completes.
extern "C" void func_004A4DE0(u32 base, int format, int stride, int x, int y,
                              int width, int height, u32 source) {
    RenderContext *context = (RenderContext *)spr_base();
    // The setup helper reads the packed destination from the first word.
    union { Header header; u32 words[4]; } destination;
    destination.words[0] = ((base >> 6) & 0xffff) | (((stride >> 6) & 0xff) << 16)
                         | ((u32)format << 24);
    // Traverse the shared word buffer in 16-byte packet units.
    Packet *p = (Packet *)context->cursor;
    int remaining = func_004A4CF0(&p[1].gif, &destination.header, x, y, width, height);
    if (remaining) {
        context->uploadQuadwords += remaining;
        // CNT covers five setup entries and the first IMAGE tag.
        p->dma.control = 0x10000006;
        p->dma.vif = 0x11000000;
        p->dma.direct = 0x51000006;
        p->dma.address = 0;
        p += 6;
        do {
            int chunk = remaining <= 0x7ff8 ? remaining : 0x7ff8;
            remaining -= chunk;
            p->gif.image(chunk, remaining == 0);
            ++p;
            p->dma.reference(source, chunk);
            ++p;
            if (remaining) {
                source += chunk * 16;
                // Another CNT carries just the next IMAGE tag.
                p->dma.control = 0x10000001;
                p->dma.address = 0;
                p->dma.vif = 0;
                p->dma.direct = 0x51000001;
                ++p;
            }
        } while (remaining);
        context->cursor = (u32 *)p;
    }
}
