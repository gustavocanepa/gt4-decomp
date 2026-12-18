/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void mXmlHandle__destroy(void *, int) throw();
extern "C" void mXml__initHandleFromCast(void *, void *) throw();
extern "C" int func_0026D320(void *, char *, int, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(void *);
extern "C" int adhoc__readWordAtMinus0x10Via0x10(void *);
struct Value {
    void *obj; char pad[12];
    Value(void *src) { hInt__initHandleFromCast(this, src); }
    ~Value() { HInt__dtor(this, 2); }
    void *get() const { return obj; }
};
struct Holder {
    void *obj; char pad[12];
    Holder(void *src) { mXml__initHandleFromCast(this, src); }
    ~Holder() { mXmlHandle__destroy(this, 2); }
    void *get() const { return obj; }
};
extern "C" void MXml__parse(void *arg0, void *arg1, int count, char *args) {
    void *buf0[4];
    int flag;
    if (count > 0) {
        flag = 1;
        hString__initHandleFromCast(buf0, args);
        if (count >= 2) {
            Value value(args + 4);
            flag = adhoc__readWordAt0x10_002FE250(value.get()) == 1;
        }
        {
            Holder holder(arg1);
            void *obj = holder.get();
            char *text = func_00314AD8(buf0[0]);
            func_0026D320(obj, text, adhoc__readWordAtMinus0x10Via0x10(buf0[0]), flag);
        }
        hStringHandle__destroy(buf0, 2);
    }
}
