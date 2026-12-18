struct S {
    int m0;
    char *vtbl;
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(char *, void *);
};

extern "C" void mSceneViewFace__virtual_85(void *arg0, void *arg1);
extern "C" S *ui__readWordAt0xA4_00206868(void *arg0);
extern "C" S *ui__readWordAt0x5C_0025C300(S *arg0);

extern "C" void mPhotoMapWindow__virtual_85(void *arg0, void *arg1) {
    S *s;

    mSceneViewFace__virtual_85(arg0, arg1);
    s = ui__readWordAt0xA4_00206868(arg0);
    while (s != 0) {
        VEntry *e = (VEntry *)(s->vtbl + 0x2B0);
        e->fn((char *)s + e->delta, arg1);
        s = ui__readWordAt0x5C_0025C300(s);
    }
}
