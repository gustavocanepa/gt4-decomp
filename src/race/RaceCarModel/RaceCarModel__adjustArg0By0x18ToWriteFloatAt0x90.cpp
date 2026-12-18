struct RaceCarModelLayout {
    char pad0[0x18];
    char car_model[0x5C8];
};

extern "C" void engine__writeFloatAt0x90_004519A0(void *arg0);

extern "C" void RaceCarModel__adjustArg0By0x18ToWriteFloatAt0x90(RaceCarModelLayout *arg0) {
    engine__writeFloatAt0x90_004519A0(arg0->car_model);
}
