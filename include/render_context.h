#ifndef GT4_RENDER_CONTEXT_H
#define GT4_RENDER_CONTEXT_H

// Partial view of the renderer's scratchpad at 0x70002000.
// See knowledge/renderer-scratchpad.md for field offsets and evidence.
// On the EE, unsigned long is 64 bits and pointers are 32 bits.
struct RenderContext {
    char prefix[0x120];
    unsigned long commonRegisters[10];
    unsigned long contextRegisters[13];
    unsigned long dirtyRegisters;
    unsigned long emittedRegisters;
    unsigned long enabledRegisters;

    // The command buffer grows from both ends. The cursor advances
    // through VIF1 packets while GIF packets are reserved from the top.
    unsigned int bufferStart;
    int bufferSizeBytes;
    unsigned int *cursor;
    unsigned int *bufferTop;
    int addressMode;
    unsigned int addressMask;
    unsigned int *chainLink;
    unsigned int *mainList;
    unsigned int *subList;

    char gap[8];
    void (*itemCallback)(unsigned short);
    unsigned int readbackCallback;
    unsigned int readbackArgument;

    char unmodeledState[0x102c - 0x228];
    // Payload only. DMA tags and transfer setup are excluded.
    int uploadQuadwords;     // VIF1 DIRECTHL via cursor
    int gifUploadQuadwords;  // GIF chain via bufferTop
};

#endif
