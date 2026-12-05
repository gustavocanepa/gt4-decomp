/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 74 instructions differ. Not part of the build. */
struct Dir {
    unsigned char len;
    unsigned char ext;
    int lba __attribute__((packed));
    char pad6[0x13];
    unsigned char flags;
    char pad1A[0x16];
};
extern char D_006C8420[];
extern "C" int func_00548E20(int *, Dir *, int) throw();
extern "C" signed char *func_00548DA0(signed char *) throw();
extern "C" char *func_005A6AB0(char *, const signed char *, int);
extern "C" char *func_005A5DC8(char *, const char *);
extern "C" Dir *func_00548FA8(char *, int) throw();
extern "C" void func_00548A70(void) throw();
extern "C" void func_005485B0(void) throw();
struct U32 { int v __attribute__((packed)); };
extern "C" Dir *func_00549130(signed char *path, int base, int *out) {
    char name[0x110];
    int size;
    Dir root;
    Dir *e;
    int sect;
    int more;
    if (func_00548E20(&size, &root, base)) {
        U32 *p = (U32 *)&root.lba; sect = p->v + base; if (out) *out = size;
        for (;;) {
            
            signed char *next = func_00548DA0(path);
            int len = next - path;
            more = *next != 0;
            func_005A6AB0(name, path, len);
            path = next;
            name[len] = 0;
            if (!more) func_005A5DC8(name, D_006C8420);
            e = func_00548FA8(name, sect);
            if (!e) break;
            p = (U32 *)&e->lba; if (!more) return e; if (!(e->flags & 2)) break; sect = p->v + base;
        }
    } else {
        func_00548A70();
    }
    func_005485B0();
    return 0;
}
