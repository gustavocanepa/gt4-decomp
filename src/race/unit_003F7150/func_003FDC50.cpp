/* compiler: ee-gcc2.96-no-strict-aliasing */
struct CourseNode;
struct Race { char pad[0x80]; void *course; };
struct Car { char pad[0x30]; float pos; char pad34[8]; int id; };
extern "C" int func_00396098(void *course, CourseNode **nodes, int max, float pos, int id, float range);

/* Collects the course nodes within 500 of the car; returns their number. */
extern "C" int func_003FDC50(Race *race, Car *car, CourseNode **nodes, int max) {
    return func_00396098(race->course, nodes, max, car->pos, car->id, 500.0f);
}
