/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "render_context.h"
#include "spr.h"

typedef unsigned int u32;

struct ReadbackChunk {
    enum { MaxQuadwords = 0xfff8, MoreChunks = 1 };

    int quadwords;
    u32 dmaDestination;
    u32 callbackOrMarker;
    u32 callbackArgument;
};

extern "C" void func_004AAFF0(RenderContext *);
extern "C" int func_004A1F60(RenderContext *, int) throw();
extern "C" u32 *func_004A1FA8(RenderContext *, u32) throw();
extern "C" int func_004ABB88(void *, u32 *, int, int, int, int);

static inline u32 dmaAddress(u32 address) {
    // DMAC selects scratchpad with bit 31 instead of the CPU segment bits.
    u32 segment = address & 0x70000000;
    address &= 0x0fffffff;
    if (segment == 0x70000000)
        address |= 0x80000000;
    return address;
}

// The caller supplies command space and keeps the destination available
// until the asynchronous readback completes.
extern "C" void func_004A5178(u32 base, u32 format, int bufferWidth, int x, int y,
                              int width, int height, u32 destination) {
    RenderContext *ctx = (RenderContext *)spr_base();
    func_004AAFF0(ctx);
    func_004A1F60(ctx, 0x40000);
    func_004A1FA8(ctx, 0x40000);

    // Pack the source half of BITBLTBUF, rounding the pitch up to 64 pixels.
    bufferWidth += 63;
    base >>= 6;
    u32 source = (base & 0xffff) | (((bufferWidth >> 6) & 0xff) << 16) | (format << 24);

    // Interrupt after the six-quadword GS packet. The VIF1 DMA handler
    // reads the descriptors following it from the channel tag address.
    u32 *packet = ctx->cursor;
    packet[0] = 0x90000006; // CNT with IRQ
    packet[3] = 0x51000006; // DIRECTHL
    packet[1] = 0;
    packet[2] = 0x13000000; // FLUSHA
    packet += 4;
    int remaining = func_004ABB88(packet, &source, x, y, width, height);
    packet += 24; // Six quadwords written by func_004ABB88.

    ReadbackChunk *chunk = (ReadbackChunk *)packet;
    if (remaining > ReadbackChunk::MaxQuadwords) {
        int limit = ReadbackChunk::MaxQuadwords;
        do {
            chunk->quadwords = limit;
            chunk->dmaDestination = dmaAddress(destination);
            chunk->callbackOrMarker = ReadbackChunk::MoreChunks;
            chunk->callbackArgument = 0;
            remaining -= limit;
            destination += limit * 16;
            ++chunk;
        } while (remaining > limit);
    }

    // Only the final chunk carries the callback. An exact multiple of the
    // limit must leave one full chunk here for func_004AB9C0 to complete.
    chunk->quadwords = remaining;
    chunk->dmaDestination = dmaAddress(destination);
    chunk->callbackOrMarker = ctx->readbackCallback;
    chunk->callbackArgument = ctx->readbackArgument;
    ++chunk;
    ctx->cursor = (u32 *)chunk;
}
