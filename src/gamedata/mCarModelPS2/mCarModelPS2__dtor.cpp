/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
#define M2C_FIELD(p,t,o) (*(t)((char *)(p)+(o)))
extern char mCarModelPS2__vtable[],D_006885F0[],D_00688628[],D_0068FD70[];
extern "C" void mCarModel__dtor(void *,s32);
extern "C" void func_00154B78(void *,s32) throw();
extern "C" void func_00154BB8(void *) throw();
extern "C" void gamedata__clearWordPairAt0x4And0x8(void *) throw();
extern "C" void func_001574E8(void *);
extern "C" void func_001D5020(void *,s32);
extern "C" void adhoc__deallocateAligned(void *,s32,s32,const char *);
extern "C" void ShowRoomCar__dtor(void *,s32);
extern "C" s32 func_00450AD0(void *);
extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(void *,s32);
extern "C" void network__destroyAndDeleteIfOwned_004AFCE8(void *,s32);
extern "C" void func_00574DA8(void *,s32);
extern "C" void free(s32) throw();
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_005768D8(void *);
extern "C" void func_00578908(s32);
extern "C" void libstream__passZeroAsArg1_00578AF0(s32);
extern "C" void mCarModelPS2__dtor(char *self, s32 deleteFlags) {
    char *temp_s1;
    char *temp_s2;
    char *temp_s4;

    temp_s2 = self + 0x11C;
    temp_s4 = self + 0x164;
    *(void **)(self+4) = mCarModelPS2__vtable;
    temp_s1 = self + 0x1B4;
    M2C_FIELD(self, s32 *, 0x160) = 1;
    M2C_FIELD(self, s32 *, 0x1C8) = 1;
    M2C_FIELD(self, s32 *, 0x1CC) = 1;
    M2C_FIELD(self, s32 *, 0x1D0) = 1;
    M2C_FIELD(self, s32 *, 0x1D4) = 1;
    gamedata__clearWordPairAt0x4And0x8(temp_s4);
    acquireLock(temp_s2);
    M2C_FIELD(self, s32 *, 0x158) = 0;
    M2C_FIELD(self, s32 *, 0x15C) = 1;
    M2C_FIELD(self, s32 *, 0x1DC) = 1;
    func_005768D8(temp_s2);
    releaseLock(temp_s2);
    func_001574E8(self);
    func_001574E8(self);
    func_00154BB8(temp_s1);
    func_00154BB8(temp_s1);
    func_00578908(M2C_FIELD(self, s32 *, 0x14C));
    libstream__passZeroAsArg1_00578AF0(M2C_FIELD(self, s32 *, 0x14C));
    M2C_FIELD(self, s32 *, 0x174) = 0;
    func_00450AD0(self + 0x2A4);
    free(M2C_FIELD(self, s32 *, 0x8A4));
    free(M2C_FIELD(self, s32 *, 0x8A0));
    free(M2C_FIELD(self, s32 *, 0x89C));
    free(M2C_FIELD(self, s32 *, 0x9C));
    func_001D5020(self + 0x8AC, 2);
    ShowRoomCar__dtor(self + 0x864, 2);
    char *p0=self+0x2B0;
    *(void **)p0=D_006885F0;
    engine__resetVptrAndDeleteIfOwned_004574A0(p0,0);
    char *p1=self+0x2A8;
    *(void **)p1=D_00688628;
    engine__resetVptrAndDeleteIfOwned_004574A0(p1,0);
    func_00154B78(temp_s1, 2);
    func_00154B78(self + 0x1A0, 2);
    func_00154B78(self + 0x18C, 2);
    func_00154B78(self + 0x178, 2);
    func_00154B78(temp_s4, 2);
    func_00574DA8(temp_s2, 2);
    func_00574DA8(self + 0xEC, 2);
    network__destroyAndDeleteIfOwned_004AFCE8(self + 0xA8, 2);
    mCarModel__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xA60, 4, D_0068FD70);
    }
}
