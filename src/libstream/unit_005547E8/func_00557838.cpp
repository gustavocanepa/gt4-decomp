#include "libstream/motion_platform.h"

extern char D_00655290[];
extern "C" int func_00566FF8(void *ctx, int port, char *buf, int size);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);
extern "C" char *func_005A5EF4(const char *s, int c);
extern "C" void func_00556EA0(MotionPlatform *self) throw();
extern "C" int func_00594470(const char *a, const char *b, unsigned int n);
extern "C" void func_00556F30(MotionPlatform *self) throw();
extern "C" unsigned func_00556E48(MotionPlatform *self, PlatformPose *v) throw();
extern "C" int func_005A5AD8(const char *s, const char *fmt, ...);
extern "C" void *func_005A48D8(void *dst, int c, unsigned int n);

extern "C" void func_00557838(MotionPlatform *self) {
    char buf[0x40];
    int n = func_00566FF8(D_00655290, self->id, buf, 0x40);
    if (n == 0) return;
    if (self->wp + n >= (u8 *)&self->wp) {
        self->wp = self->line;
        return;
    }
    memcpy(self->wp, buf, n);
    self->wp += n;
    if (func_005A5EF4((char *)self->line, '\n') == 0) return;
    if (self->line[0] == 'E') {
        func_00556EA0(self);
    } else if (self->line[0] == 'D') {
        switch (self->line[1]) {
        case 'E':
        case 'F':
            break;
        case 'M':
            if (func_00594470((char *)self->line, "DM  3  3  3  3  3  3", 0x14) == 0) {
                PlatformPose v = { 100.0, 100.0, 100.0, 0.0, 0.0, 0.0 };
                func_00556F30(self);
                func_00556E48(self, &v);
            }
            break;
        case 'G':
            func_005A5AD8((char *)self->line, "%s %d %d %d %d %d %d", buf, &self->values[0], &self->values[1], &self->values[2], &self->values[3], &self->values[4], &self->values[5]);
            break;
        case 'V':
            break;
        }
    }
    func_005A48D8(self->line, 0, 0x40);
    self->wp = self->line;
}
