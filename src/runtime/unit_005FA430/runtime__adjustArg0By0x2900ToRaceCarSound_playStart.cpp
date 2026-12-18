struct Obj;

extern "C" void RaceCarSound__playStart(Obj *arg0);

extern "C" void runtime__adjustArg0By0x2900ToRaceCarSound_playStart(char *arg0) {
    RaceCarSound__playStart((Obj *)(arg0 + 0x2900));
}
