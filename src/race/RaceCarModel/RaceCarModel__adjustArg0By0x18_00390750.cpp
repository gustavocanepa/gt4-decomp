struct RaceCarModelLayout {
    char pad0[0x18];
    char car_model[0x5C8];
};

extern "C" void engine__passZeroAsArg0ToModelSet2_registerExternalTexSet(void *arg0);

extern "C" void RaceCarModel__adjustArg0By0x18_00390750(RaceCarModelLayout *arg0) {
    engine__passZeroAsArg0ToModelSet2_registerExternalTexSet(arg0->car_model);
}
