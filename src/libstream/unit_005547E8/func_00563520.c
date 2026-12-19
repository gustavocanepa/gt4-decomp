/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Sets up the decoder for a new sequence, modelled on the MPEG Software
   Simulation Group's mpeg2decode Initialize_Sequence() (mpeg2dec.c).
   Returns 1 when no sequence header has been read. Otherwise rounds the
   picture size up to whole macroblocks (frame-coded sequences in 16-line
   rows, field-coded ones in 32-line pairs), reports the coded size through
   the output hook, and (re)allocates the frame buffers for 4:2:0 pictures
   of 384 bytes per macroblock when the required size has changed. */

typedef struct OutputHook {
    char pad[0x20];
    int (*setSize)(int arg, int *size);  /* 0x20 */
    int arg;                              /* 0x24 */
} OutputHook;

typedef struct FrameBuffers {
    int allocated;                        /* 0x00 */
    int size;                             /* 0x04 */
} FrameBuffers;

extern OutputHook D_0064C480;
extern FrameBuffers D_00874378;

extern int D_00654D80;                    /* mb_width */
extern int D_00654D84;                    /* mb_height */
extern int D_00654D90;                    /* horizontal_size */
extern int D_00654D94;                    /* vertical_size */
extern int D_00654D98;                    /* sequence header seen */
extern int D_00654D9C;                    /* progressive_sequence */

void func_005636E8(int size);
void func_00563748(void);
void func_00563778(void);

int func_00563520(void)
{
    int size[2];
    int bytes;

    if (!D_00654D98)
        return 1;

    D_00654D80 = (D_00654D90 + 15) / 16;
    D_00654D84 = D_00654D9C ? (D_00654D94 + 15) / 16 : (D_00654D94 + 31) / 32;

    size[0] = 16 * D_00654D80;
    size[1] = 16 * D_00654D84;
    D_0064C480.setSize(D_0064C480.arg, size);

    bytes = D_00654D80 * D_00654D84 * 384;
    if (!D_00874378.allocated) {
        func_005636E8(bytes);
    } else if (D_00874378.size != bytes) {
        func_00563748();
        func_005636E8(bytes);
    }
    func_00563778();
    return 0;
}
