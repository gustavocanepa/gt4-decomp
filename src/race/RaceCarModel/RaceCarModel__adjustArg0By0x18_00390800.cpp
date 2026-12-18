struct RaceCarModelLayout {
    char pad0[0x18];
    char car_model[0x5C8];
};

extern "C" void func_00453028(void *arg0);

extern "C" void RaceCarModel__adjustArg0By0x18_00390800(RaceCarModelLayout *arg0) {
    func_00453028(arg0->car_model);
}
