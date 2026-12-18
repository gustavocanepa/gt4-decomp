/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;

struct Obj {
    char pad0[0xA0];
    s32 *key;
    s32 a4;
    char pad1[0xB4 - 0xA8];
    u32 b4;
};
struct Node { s32 pad[2]; s32 v8; };

extern "C" void mTextFace__virtual_67(void);
extern "C" s32 ui__adjustArg1By0x30ToRefHandle_copyRetained(s32 *, void *);
extern "C" void mWindowContextHandle__destroy(void *, int);
extern "C" void func_0026AAD8(s32 *, s32, void *, s32, s32, s32);
extern "C" void RefHandle__destroy_00291048(void *, int);
extern "C" s32 ui__maskWordAt0xB4With0x1(void *);
extern "C" s32 ui__testBit1At0xB4(void *);
extern "C" s32 ui__testBit2At0xB4(void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void mFlashFace__virtual_67(Obj *self) {
    s32 buf[4];
    s32 tmp[4];
    s32 **key = &self->key;
    mTextFace__virtual_67();
    if ((*key)[-4] != 0 && self->a4 == 0) {
        s32 *dst = (s32 *)((char *)self + ((self->b4 >> 1) & 4) + 0xA8);
        s32 s1, s2, s0;
        s32 *t = tmp;
        ui__adjustArg1By0x30ToRefHandle_copyRetained(t, self);
        s1 = t[0];
        s2 = ui__maskWordAt0xB4With0x1(self);
        s0 = ui__testBit1At0xB4(self);
        func_0026AAD8(buf, s1, key, s2, s0, ui__testBit2At0xB4(self));
        if (dst != buf) {
            s32 nv = buf[0];
            if (nv != 0)
                RefCounter__retain(nv);
            if (*dst != 0)
                RefCounter__release(*dst);
            *dst = nv;
        }
        RefHandle__destroy_00291048(buf, 2);
        mWindowContextHandle__destroy(t, 2);
        Node *n = (Node *)*(s32 *)((char *)self + ((self->b4 >> 1) & 4) + 0xA8);
        self->a4 = (s32)n;
        if (n != 0)
            n->v8 = 1;
    }
}
