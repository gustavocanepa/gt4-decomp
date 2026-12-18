extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMeterBase__vtable;

struct RaceRoundTachometerBaseDtorLayout {
    char pad0[0x14];
    void *unk14;
};

extern "C" void RaceRoundTachometerBase__dtor(struct RaceRoundTachometerBaseDtorLayout *self, int deleteFlags) {
    self->unk14 = &RaceMeterBase__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
