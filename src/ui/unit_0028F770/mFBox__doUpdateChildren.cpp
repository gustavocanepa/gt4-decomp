/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;
struct Rect { char pad[8]; f32 x; f32 y; };
extern "C" {
f32 ui__readFloatAt0xB0(void *);
f32 ui__readFloatAt0xB4_00200EB8(void *);
f32 ui__readFloatAt0xB8_00200EC8(void *);
f32 ui__readFloatAt0xBC(void *);
void *ui__readWordAt0xA4_00206868(void *);
void func_00207208(void *, void *, void *);
s32 func_002073D8(void *, void *);
Rect *ui__add0x44ToInput_0025BF60(void *);
void *ui__readWordAt0x5C_0025C300(void *);
void func_00263B80(void *, f32 *, f32 *);
void mFBox__doUpdateChildren(void *arg0, void *arg1) {
    f32 sp[2];
    void *s0 = ui__readWordAt0xA4_00206868(arg0);
    f32 mx = 0.0f;
    f32 my = 0.0f;
    if (s0 != 0) {
        do {
            func_00207208(arg0, arg1, s0);
            if (func_002073D8(arg0, s0) != 0) {
                func_00263B80(s0, &sp[0], &sp[1]);
                if (my < sp[0]) my = sp[0];
                if (mx < sp[1]) mx = sp[1];
            }
            s0 = ui__readWordAt0x5C_0025C300(s0);
        } while (s0 != 0);
    }
    f32 a = ui__readFloatAt0xB0(arg0);
    f32 b = ui__readFloatAt0xB4_00200EB8(arg0);
    f32 c = ui__readFloatAt0xB8_00200EC8(arg0);
    f32 d = ui__readFloatAt0xBC(arg0);
    Rect *r = ui__add0x44ToInput_0025BF60(arg0);
    r->x = my + (a + b);
    r->y = mx + (c + d);
}
}
