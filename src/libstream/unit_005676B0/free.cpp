extern "C" void func_00572930(void *heap, char *ptr);
extern char D_008744D0[];

extern "C" void free(void *arg0) throw()
{
    func_00572930(D_008744D0, (char *)arg0);
}
