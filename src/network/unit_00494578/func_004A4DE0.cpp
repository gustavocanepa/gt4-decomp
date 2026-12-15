/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
#include "render_context.h"

typedef unsigned int u32;
typedef unsigned long long u64;

struct Entry { u64 data, reg; };
struct Header { u32 base:24, psm:8; };
extern "C" int func_004A4CF0(Entry *, Header *, int x, int y, int width, int height);

// Same two-word packet writer as the transfer setup routine.
#define SET64(dst, val, addr) do { \
    u64 data = (val); \
    u64 reg = (addr); \
    Entry *q = (dst); \
    q->reg = reg; \
    q->data = data; \
} while (0)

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
            // Set EOP only on the final IMAGE tag.
            SET64(&p->gif, (u64)chunk | (remaining == 0 ? 0x0800000000008000ULL
                                                        : 0x0800000000000000ULL), 0);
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
