struct S { char pad[0x38]; unsigned (*arr)[10]; char pad2[0x75]; unsigned char flag; };
unsigned *func_004C86E0(void *dictionary, int i) {
    struct S *p = dictionary;
    if (p == 0 || p->flag == 0) return 0;
    return p->arr[i];
}
