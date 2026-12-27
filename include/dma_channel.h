#ifndef GT4_DMA_CHANNEL_H
#define GT4_DMA_CHANNEL_H

/* The three graphics DMA register blocks initialized by func_004A0D98.
 * The original table at 0x00629DC8 holds the VIF0, VIF1 and GIF register
 * addresses, respectively. The following word is zero; its role is unknown.
 * Fields are named from the DMA accesses, in EE register order. */
typedef struct GraphicsDmaChannel {
    unsigned int control;
    char pad04[0xC];
    unsigned int address;
    char pad14[0xC];
    unsigned int count;
    char pad24[0xC];
    unsigned int tagAddress;
    char pad34[0xC];
    unsigned int addressStack0;
    char pad44[0xC];
    unsigned int addressStack1;
    char pad54[0x2C];
    unsigned int scratchpadAddress;
} GraphicsDmaChannel;

extern volatile GraphicsDmaChannel *D_00629DC8[3];

#endif
