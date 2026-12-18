extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceValueDisplayBase__vtable;

struct RaceGasConsumptionDisplayDtorLayout {
    char pad0[0x14];
    void *unk14;
};

extern "C" void RaceGasConsumptionDisplay__dtor(struct RaceGasConsumptionDisplayDtorLayout *self, int deleteFlags) {
    self->unk14 = &RaceValueDisplayBase__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
