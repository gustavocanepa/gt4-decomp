struct Vec3 { float x, y, z; };

struct CarModel;

struct RaceCarModelLayout {
    char pad0[0x18];
    char car_model[0x5C8];
};

extern "C" void func_00451238(CarModel *self, Vec3 *min, Vec3 *max);

/* The bounding box of the car model (func_00451238). */
extern "C" void RaceCarModel__virtual_38(RaceCarModelLayout *arg0, Vec3 *min, Vec3 *max) {
    func_00451238((CarModel *)arg0->car_model, min, max);
}
