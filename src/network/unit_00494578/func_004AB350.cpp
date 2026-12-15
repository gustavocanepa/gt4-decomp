/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "render_context.h"

extern char D_0062A040[];
extern char D_0062A050[];
extern char D_0062A060[];
extern "C" int func_004AB318(int, long, char *, void *) throw();

extern "C" int func_004AB350(RenderContext *ctx, int start) {
    int quadwords = 0;
    int out = start;
    unsigned long dirty = ctx->dirtyRegisters;
    unsigned long selected = dirty & ctx->enabledRegisters;
    unsigned long mask = (selected >> 32);
    mask &= 0x3FF;
    if (selected == 0) return quadwords;
    ctx->dirtyRegisters = dirty & ~selected;
    ctx->emittedRegisters = ctx->emittedRegisters | selected;
    if (mask != 0) {
        out = func_004AB318(start, mask, D_0062A040, ctx->commonRegisters);
    }
    mask = selected & 0x1FFF;
    if (mask != 0) {
        out = func_004AB318(out, mask, D_0062A050, ctx->contextRegisters);
    }
    mask = (selected >> 16);
    mask &= 0x1FFF;
    if (mask != 0) {
        out = func_004AB318(out, mask, D_0062A060, ctx->contextRegisters);
    }
    quadwords = (out - start) >> 4;
    return quadwords;
}
