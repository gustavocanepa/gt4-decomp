#include "car_collision.h"
extern "C" void func_0045E9D8(CarCollision::Body *);
extern "C" void func_0045D0E0(CarCollision::Body *arg0);

extern "C" void func_0045C578(CarCollision::Body *arg0) {
    CarCollision::Body *s0 = arg0;
    func_0045E9D8(s0);
    func_0045D0E0(s0);
}
