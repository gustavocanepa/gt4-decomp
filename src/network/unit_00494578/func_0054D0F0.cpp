/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int Quadword __attribute__((mode(TI)));

// SETVQ takes 16 RGB555 entries, transferred as two aligned FIFO writes.
union VectorPalette {
    unsigned short rgb555[16];
    Quadword blocks[2];
};

extern const VectorPalette D_0064C460;
extern "C" void func_0054D3A8();
extern "C" void func_0054D470();
extern "C" void func_0054D530(int, int);

#define IPU_CTRL (*(volatile int *)0x10002010)
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_IN_FIFO (*(volatile Quadword *)0x10007010)

enum IpuCommand { BCLR = 0, SETVQ = 0x60000000 };
enum IpuState { ResetPending, Idle };

static inline void waitForIpu()
{
    while (IPU_CTRL < 0) {}
}

static inline volatile unsigned int &commandPort(IpuState state)
{
    if (state == Idle)
        return IPU_CMD;

    // BCLR must wait for the preceding reset to finish.
    waitForIpu();
    return IPU_CMD;
}

template<IpuCommand Command>
static inline void issueCommand(IpuState state)
{
    (void)(commandPort(state) = Command);
    __asm__ volatile("sync" ::: "memory");
    waitForIpu();
}

static inline void pushQuadword(Quadword data)
{
    // Discard the assignment result to avoid reading back the input FIFO.
    (void)(IPU_IN_FIFO = data);
    __asm__ volatile("sync" ::: "memory");
}

static inline void resetInput()
{
    (void)(IPU_CTRL = 0x40000000);
    __asm__ volatile("sync" ::: "memory");
    issueCommand<BCLR>(ResetPending);
}

static inline void loadVectorTable(const VectorPalette &palette)
{
    pushQuadword(palette.blocks[0]);
    pushQuadword(palette.blocks[1]);
    issueCommand<SETVQ>(Idle);
}

extern "C" void func_0054D0F0()
{
    resetInput();

    // Both quantization matrix uploads wait for completion, so the IPU
    // is idle when the palette goes into the FIFO.
    func_0054D3A8();
    func_0054D470();
    loadVectorTable(D_0064C460);

    func_0054D530(0, 0);
    resetInput();
}
