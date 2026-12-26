/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Constructs the printer object: default print settings, the image loaded from D_00693F00, cleared job
   and thread state, a 0x166666-byte work buffer and the printer driver module, whose path depends on
   the prefix of D_0068BAE8. busy, progress and cancel are shared with the thread that func_001CA7B0
   creates: it sets busy, func_001C9C68 writes progress and reads cancel, func_0019A928 sets cancel. */
typedef void (*Done)(void *arg, int ok, const char *msg);
struct Inner;
struct Image {
    int f0, f4, f8;
    int width, height;
    Image(const char *path) __asm__("func_001CB1D0");
};
extern "C" {
int func_00554350(void);
void func_00554620(int);
void *func_00575E60(int align, unsigned size);
int func_00578B50(unsigned int, int);
void func_00101C50(int, void *, int, int);
int func_00594470(const char *, const char *, int);
int func_00576F70(const char *, const char *, const char *, int, void *);
}
extern char D_0068BAE8[];
extern const char D_00693F00[];
extern const char D_00693F20[];
extern const char D_00693F28[];
extern const char D_00693F38[];
struct Printer {
    Inner *p0;
    int paper;
    int quality;
    int border;
    int fit;
    float margin;
    int color;
    int copies;
    Image image;
    int x, y;
    volatile int busy;       /* 0x3C */
    volatile float progress; /* 0x40 */
    volatile int cancel;     /* 0x44 */
    int state;
    Done done;
    void *arg;
    int active;
    int thread;
    int handle;
    int current;
    void *buffer;
    int module;
    int printerId;
    int flags;
    int mode;
    int status;
    Printer() __asm__("func_001C9468");
};
Printer::Printer()
    : paper(4), quality(8), border(1), fit(0), margin(3.0f), color(1), copies(1), image(D_00693F00) {
    busy = 0;
    progress = 0.0f;
    cancel = 0;
    state = 0;
    done = 0;
    arg = 0;
    active = 0;
    thread = 0;
    handle = 0;
    current = 0;
    buffer = 0;
    module = -1;
    printerId = -1;
    flags = 0;
    mode = 0;
    status = 0;
    func_00554620(func_00554350());
    buffer = func_00575E60(0x100, 0x166666);
    func_00101C50(func_00578B50(1, -1), buffer, 0x166666, 0x20);
    int r = func_00594470(D_0068BAE8, D_00693F20, 4);
    int result = -10;
    module = func_00576F70(D_0068BAE8, r == 0 ? D_00693F28 : D_00693F38, 0, 0, &result);
}
