/* Sets six values to 0.0 through their setters (race__writeFloatAt0x3CVia0x0 .. race__writeFloatAt0x50Via0x0). The values are unnamed. */
struct Obj;
typedef float f32;

extern "C" void race__writeFloatAt0x3CVia0x0(Obj **self, f32 fparg0);
extern "C" void race__writeFloatAt0x40Via0x0(Obj **self, f32 fparg0);
extern "C" void race__writeFloatAt0x44Via0x0(Obj **self, f32 fparg0);
extern "C" void race__writeFloatAt0x48Via0x0(Obj **self, f32 fparg0);
extern "C" void race__writeFloatAt0x4CVia0x0(Obj **self, f32 fparg0);
extern "C" void race__writeFloatAt0x50Via0x0(Obj **self, f32 fparg0);

extern "C" void func_00406E28(Obj **self) {
    f32 zero = 0.0f;
    race__writeFloatAt0x3CVia0x0(self, zero);
    race__writeFloatAt0x40Via0x0(self, zero);
    race__writeFloatAt0x44Via0x0(self, zero);
    race__writeFloatAt0x48Via0x0(self, zero);
    race__writeFloatAt0x4CVia0x0(self, zero);
    race__writeFloatAt0x50Via0x0(self, zero);
}
