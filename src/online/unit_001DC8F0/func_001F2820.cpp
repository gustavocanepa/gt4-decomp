struct Handle {
    void *p;
    char pad[0xC];
};

extern char D_00645570[];
extern int func_004F2660(void *, int, int);
extern void mUpdateContext__Sync(int);
extern int func_001F1368(void *);
extern void func_001F2C88(Handle *, void *, int);
extern "C" void hArrayHandle__initRetained(Handle *, int *);
extern "C" Handle *hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void hArrayHandle__destroy(Handle *, int);
extern "C" void hArrayHandle__copyRetained(Handle *, Handle *);

Handle *func_001F2820(Handle *ret, void *ctx, int a, int b)
{
    Handle list;
    Handle item;
    Handle tmp;
    int zero;
    int count;
    int i;

    while (!func_004F2660(D_00645570, a, b))
        mUpdateContext__Sync(1);
    if (!func_001F1368(ctx)) {
        zero = 0;
        hArrayHandle__initRetained(ret, &zero);
        return ret;
    }
    hArray__allocateHandle_002EFBF0(&list);
    count = *(int *)(*(char **)(D_00645570 + 0x5A8) + 0x5B30);
    for (i = 0; i < count; i++) {
        func_001F2C88(&item, ctx, i);
        func_002EEEB0(&tmp, list.p, &item);
        RefHandle__destroy_00309378(&tmp, 2);
        hArrayHandle__destroy(&item, 2);
    }
    hArrayHandle__copyRetained(ret, &list);
    hArrayHandle__destroy(&list, 2);
    return ret;
}
