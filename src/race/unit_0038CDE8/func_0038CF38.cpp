struct State {
    char pad[0x38];
    float base;
    float base2;
    char pad40[0x84];
    float x;
    float y;
    float z;
};

extern "C" State *race__readWordAt0x50Via0x8OrZero(void *o);

extern "C" float func_0038CF38(void *o) {
    if (race__readWordAt0x50Via0x8OrZero(o)->x == 0.0f && race__readWordAt0x50Via0x8OrZero(o)->y == 0.0f && race__readWordAt0x50Via0x8OrZero(o)->z == 0.0f)
        return 0.0f;
    return race__readWordAt0x50Via0x8OrZero(o)->z - race__readWordAt0x50Via0x8OrZero(o)->base2;
}
