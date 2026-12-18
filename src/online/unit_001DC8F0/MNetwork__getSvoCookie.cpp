extern "C" void mHttpHandle__destroy(void *, int);
extern "C" void mHttp__initHandleFromCast(void *, void *);
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" unsigned char *online__add0xB4ToInput(unsigned char *);
extern "C" void func_004E82C0(void *, const char *);
extern "C" void MNetwork__getSvoCookie(void *arg0, void *arg1, void *arg2, void *arg3) {
    unsigned char *buf[4];
    mHttp__initHandleFromCast(buf, arg3);
    unsigned char *p = buf[0];
    mHttpHandle__destroy(buf, 2);
    mNetwork__initHandleFromCast(buf, arg1);
    p += 0x10;
    func_004E82C0(p, (const char *)online__add0xB4ToInput(buf[0]));
    mNetworkHandle__destroy(buf, 2);
}
