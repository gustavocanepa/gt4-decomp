struct RaceCarModelLayout {
    char pad0[0x18];
    char car_model[0x5C8];
};

extern "C" void engine__writeWordAt0x8C(void *arg0);

extern "C" void RaceCarModel__adjustArg0By0x18ToWriteWordAt0x8C(RaceCarModelLayout *arg0) {
    engine__writeWordAt0x8C(arg0->car_model);
}
