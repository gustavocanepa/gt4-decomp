typedef int s32;

struct Buf {
    s32 val;
    char pad[0xC];
};

extern "C" void mPhotoMapWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mPhotoMapWindow__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00192EA8(s32 arg0, const char *arg1);

extern "C" void func_001957B0(void *arg0, void *arg1) {
    struct Buf buf;
    mPhotoMapWindow__initHandleFromCast(&buf, arg1);
    func_00192EA8(buf.val, "camera");
    mPhotoMapWindowHandle__destroy(&buf, 2);
}
