extern "C" void func_004AB040(int id);
extern "C" void pglDepthMask(int on);
extern "C" void pglColorMask1ui(int v);
extern "C" int D_00623898;
extern "C" int D_006238B8;

extern "C" void ModelSet2__end(void)
{
    func_004AB040(4);
    func_004AB040(3);
    if (D_00623898)
        pglDepthMask(1);
    if (D_006238B8)
        pglColorMask1ui(-1);
}
