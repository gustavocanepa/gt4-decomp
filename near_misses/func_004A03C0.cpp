/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 16 of 144 instructions differ by position, 4 when the rows are aligned.
   Not part of the build.
   Initialises the graphics library once: clears the scratchpad state, resets the GS, installs the
   vertical blank, VIF1 and GS interrupt handlers, uploads the VU0 and VU1 microcode and starts the
   performance counters. func_004A0738 is the matching shutdown.

   Missing: the original clears both performance counters (mtpc $zero, 0 and mtpc $zero, 1) between
   the two control writes. With them the file has three counted asm statements and the limit is two.
   The other two rows are the register of the final 1 (v1, here v0). It follows from the number of
   separate asm statements in the counter setup: reduced to one statement the registers agree.
   This suggests that the original wrote the setup as one asm block, which is inferred.

   SET_INTERRUPT_MASK is a statement macro because an inline function gives a different order.
   func_004A0738 and func_004A0808 do the same two stores and also match with this macro. */
#include "spr.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

struct SemaParam {
    int count;
    int maxCount;
    int initCount;
    int waitThreads;
    u32 attr;
    u32 option;
};

struct Display {
    char pad0[0x10];
    int f10;
    char pad14[0x98 - 0x14];
    u8 gsRevision;
    char pad99[0xA0 - 0x99];
    int vblankHandler;
    char padA4[0xB4 - 0xA4];
    int vif1Handler;
    int gsHandler;
};

struct Scratch {
    char pad0[0x50];
    Display display;
    char pad10C[0x110 - 0x10C];
    int sema;
    int f114;
    int f118;
};

#define GS_CSR (*(volatile u64 *)0x12001000)
#define GS_IMR (*(u64 *)0x12001010)

extern u8 D_00624DC0;
extern unsigned char D_00624DD0[];
extern char D_006D3280[];
extern "C" int func_004AB430(int);
extern "C" int func_004AB548(int);
extern "C" int func_004AB668(int);
extern "C" void *func_005A48D8(void *, int, unsigned int) throw();
extern "C" int func_005ADCA0(SemaParam *) throw();
extern "C" void func_004A0890(int, int, int);
extern "C" void func_0049FEE8(void);
extern "C" void func_0057FD08(short, short, short, short);
extern "C" int func_004A0BB0(int, int);
extern "C" int func_004A0B78(int, int, int, int);
extern "C" void func_0049FF38(void);
extern "C" int func_004A0D98(void);
extern "C" void func_004AA350(unsigned char *, int);
extern "C" int func_005AD980(int, int (*)(int), int);
extern "C" int func_005AE7E8(int);
extern "C" void func_004A02A0(Scratch *);
extern "C" void func_004A12B8(int, int, int, int);

static inline void SetPerformanceControl(u32 control)
{
    __asm__ volatile("mtc0 %z0, $25" : : "dJ"(control));
}

static inline void StartPerformanceCounters(u32 control)
{
    SetPerformanceControl(0);
    __asm__ volatile("sync.p");
    SetPerformanceControl(control);
    __asm__ volatile("sync.p");
}

#define SET_INTERRUPT_MASK(p, mask)                \
    do {                                           \
        *(u64 *)((char *)(p) + 0xD0) = (mask);     \
        GS_IMR = (mask);                           \
    } while (0)

extern "C" void func_004A03C0(u8 reset, int interlace, int mode, int field)
{
    Scratch *p = (Scratch *)spr_base();
    Display *q = &p->display;
    if (D_00624DC0 != 1) {
        SemaParam sema;
        func_005A48D8(p, 0, 0x1840);
        sema.initCount = 1;
        sema.maxCount = 1;
        p->sema = func_005ADCA0(&sema);
        p->f114 = -1;
        p->f118 = 0;
        func_004A0890(interlace, mode, field);
        if (reset) {
            func_0049FEE8();
            func_0057FD08(0, interlace, mode, field);
        } else {
            GS_CSR = 0x100;
        }
        q->gsRevision = (GS_CSR >> 16) & 0xFF;
        SET_INTERRUPT_MASK(p, -0x201);
        GS_CSR = 2;
        func_004A0BB0(640, 448);
        func_004A0B78(0, 0, 640, 448);
        func_0049FF38();
        func_004A0D98();
        func_004AA350(D_00624DD0, 0x3FF0);
        q->f10 = 0;
        q->vblankHandler = func_005AD980(2, func_004AB430, 0);
        q->vif1Handler = func_005AD980(5, func_004AB548, 0);
        q->gsHandler = func_005AD980(0, func_004AB668, 0);
        func_005AE7E8(2);
        func_005AE7E8(5);
        func_005AE7E8(0);
        func_004A02A0(p);
        func_004A12B8(0, 0, 0xA80, (int)D_006D3280);
        __asm__ volatile("ctc2.i %0, $vi14" : : "r"(0x100));
        func_004A12B8(1, 0, 0x3FF0, (int)D_00624DD0);
        StartPerformanceCounters(0x8003783E);
        D_00624DC0 = 1;
    }
}
