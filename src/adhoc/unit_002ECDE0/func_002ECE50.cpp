struct Handle {
    int w[4];
};

struct Obj {
    char pad0[0x74];
    void *f74;
};

extern "C" Handle *func_002EEEB0(Handle *ret, void *self, Handle *x);
extern "C" void RefHandle__destroy_00309378(void *arg0, int arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);

extern "C" void func_002ECE50(void *arg0, void *arg1) {
    Handle h0;
    Handle h1;
    void *s1 = ((Obj *)arg0)->f74;
    hString__allocateHandle(&h1, arg1);
    func_002EEEB0(&h0, s1, &h1);
    RefHandle__destroy_00309378(&h0, 2);
    hStringHandle__destroy(&h1, 2);
}
