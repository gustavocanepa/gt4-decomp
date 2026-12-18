struct Handle {
    void *p;
    char pad[0xC];
};

extern char D_00645570[];
extern int func_004F5B10(void *);
extern char *func_004F5D00(void *, int);
extern void mUpdateContext__Sync(int);
extern int func_001F1368(void *);
extern "C" void hArrayHandle__initRetained(Handle *, int *);
extern "C" Handle *hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void hArrayHandle__destroy(Handle *, int);
extern "C" void hArrayHandle__copyRetained(Handle *, Handle *);
extern "C" void adhoc__boxInt(Handle *, int);
extern "C" void HInt__dtor(Handle *, int);

static inline void add_int(void *array, Handle *v, Handle *tmp, int value)
{
    adhoc__boxInt(v, value);
    func_002EEEB0(tmp, array, v);
    RefHandle__destroy_00309378(tmp, 2);
    HInt__dtor(v, 2);
}

Handle *func_001F49E0(Handle *ret, void *ctx)
{
    Handle list;
    Handle row;
    Handle tmp;
    Handle v1;
    Handle v2;
    Handle v3;
    int zero;
    int count;
    int i;

    while (!func_004F5B10(D_00645570))
        mUpdateContext__Sync(1);
    if (!func_001F1368(ctx)) {
        zero = 0;
        hArrayHandle__initRetained(ret, &zero);
        return ret;
    }
    hArray__allocateHandle_002EFBF0(&list);
    count = *(int *)(*(char **)(D_00645570 + 0x5A8) + 0x5B30);
    for (i = 0; i < count; i++) {
        char *entry = func_004F5D00(D_00645570, i);
        Handle *prow = &row;
        Handle *pt = &tmp;
        hArray__allocateHandle_002EFBF0(prow);
        add_int(prow->p, &v1, pt, *(int *)(entry + 0x1C));
        add_int(prow->p, &v2, pt, *(int *)(entry + 0x20));
        add_int(prow->p, &v3, pt, *(int *)(entry + 0x24));
        func_002EEEB0(pt, list.p, prow);
        RefHandle__destroy_00309378(pt, 2);
        hArrayHandle__destroy(prow, 2);
    }
    hArrayHandle__copyRetained(ret, &list);
    hArrayHandle__destroy(&list, 2);
    return ret;
}
