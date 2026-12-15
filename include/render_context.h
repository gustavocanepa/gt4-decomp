#ifndef GT4_RENDER_CONTEXT_H
#define GT4_RENDER_CONTEXT_H

// Partial view of the renderer's scratchpad at 0x70002000.
// See knowledge/renderer-scratchpad.md for field offsets and evidence.
// On the EE, unsigned long is 64 bits and pointers are 32 bits.
struct RenderContext {
    // Interrupt handlers receive a pointer to the block at +0x50.
    char prefix[0x65];
    volatile signed char readbackReadyCount;
    char interruptState[0x94 - 0x66];
    struct ReadbackChunk *currentReadback;
    char beforeRegisters[0x120 - 0x98];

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

    char beforeListFlags[0x2c2 - 0x228];
    unsigned char mainListOpen;
    unsigned char subListOpen;
    char beforeCounters[0x1020 - 0x2c4];

    // Reset at main-list start. Batches can contain multiple strips.
    int submittedVertices;
    int submittedTriangles;
    int submittedBatches;
    // Payload only, excluding DMA tags and transfer setup.
    int uploadQuadwords;     // VIF1 DIRECTHL via cursor
    int gifUploadQuadwords;  // GIF chain via bufferTop
};

#endif
