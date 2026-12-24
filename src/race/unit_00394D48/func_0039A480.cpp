/* Constructor of DirectivityMicrophone's base class (the directional response). It clears every
   field, then sets the default direction (mode 0, inner angle pi/2, no transition, no Z offset or
   transition distance) with func_0039A530 and a unit linear gain with func_0039A550.
   The class has no known name: it is named after its vtable (0x0067E260). Field names follow
   src/race/unit_0039A7A0/func_0039A7B0.cpp. */
struct D_0067E260 {
    int directionMode;
    float innerAngle;
    float outerAngle;
    float transitionAngle;
    float linearGain;
    float zOffset;
    float zTransitionDistance;

    D_0067E260();
    virtual ~D_0067E260();
};

extern "C" void func_0039A530(D_0067E260 *, int, float, float, float, float);
extern "C" float func_0039A550(D_0067E260 *, float);

D_0067E260::D_0067E260()
    : directionMode(0), innerAngle(0.0f), outerAngle(0.0f), transitionAngle(0.0f),
      linearGain(0.0f), zOffset(0.0f), zTransitionDistance(0.0f) {
    func_0039A530(this, 0, 0x1.921FB4p+0f, 0.0f, 0.0f, 0.0f);
    func_0039A550(this, 1.0f);
}
