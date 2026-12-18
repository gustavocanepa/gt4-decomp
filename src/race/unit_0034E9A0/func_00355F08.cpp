struct Obj;
extern "C" float race__readFloatAt0x788(Obj *o);
extern "C" void func_00355E40(Obj *o, float d);
extern "C" void race__writeFloatAt0x788(Obj *o, float v);

extern "C" float func_00355F08(Obj *o, float x) {
    float have = race__readFloatAt0x788(o);
    func_00355E40(o, -x);
    if (have < x) {
        float d = x - have;
        have = 0.0f;
        x -= d;
    } else {
        have -= x;
    }
    race__writeFloatAt0x788(o, have);
    return x;
}
