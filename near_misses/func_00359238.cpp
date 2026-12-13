/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (aliases d/e of self->data mixed with direct re-reads; redundant current != reported guard). Rewritten naturally it is 152 of 159 instructions off. Not part of the build. */
/* DynamicsConductor::ReportTimeDifference_Race (00359238): for each row (the count comes from a virtual call), walks
 * the finishers not yet reported, from current[i] up to reported[i]. The first finisher gets func_0035E898; each later
 * one reports its gap to the leader when it is in the last lap group (func_0035E8D0), its gap to the car ahead
 * (func_0035E8B0), and the gap back to the leader's slot for second place in two-car groups (func_0035E8B8). The last
 * car gets func_0035E8A0 and the others func_0035E8A8. current[i] is then caught up. The times and order tables are
 * 64x6 arrays; self->data is re-read in the inner loop, which gives the original's extra copies of the data pointer. */
struct Car { char pad[0x5B3]; signed char m5B3; };
struct VE { short delta; short index; int (*fn)(void *); };

struct Data {
    char pad0[0xCDE0];
    int times[64][6];       /* 0xCDE0 */
    char padD3E0[0xD400 - 0xD3E0];
    signed char reported[64];        /* 0xD400 */
    signed char current[64];         /* 0xD440 */
    signed char order[64][6];        /* 0xD480 */
};
struct Self {
    char pad0[0xC];
    Data data;
    char padX[0xF8A0 - 0xC - sizeof(Data)];
    int numCars;
    char padY[0x10140 - 0xF8A4];
    char *vtbl;
};

extern "C" Car *func_0034C190(Self *self, int car);
extern "C" void func_0035E898(Self *self, int car);
extern "C" void func_0035E8A0(Self *self, int car);
extern "C" void func_0035E8A8(Self *self, int car);
extern "C" void func_0035E8B0(Self *self, int car, int time);
extern "C" void func_0035E8B8(Self *self, int car, int time);
extern "C" void func_0035E8D0(Self *self, int car, int time);

static inline int rows(Self *self)
{
    VE *e = (VE *)(self->vtbl + 0x150);
    return e->fn((char *)self + e->delta);
}

extern "C" void DynamicsConductor__ReportTimeDifference_Race(Self *self)
{
    for (int i = 0; i < rows(self); i++) {
        Data *d = &self->data;
        if (d->current[i] != d->reported[i]) {
            for (int j = d->current[i]; j < self->data.reported[i]; j++) {
                Data *e = &self->data;
                int car = e->order[i][j];
                if (j == 0) {
                    func_0035E898(self, car);
                    func_0035E8A8(self, car);
                } else {
                    int t = e->times[i][j];
                    if (j + 1 >= func_0034C190(self, car)->m5B3)
                        func_0035E8D0(self, car, t - e->times[i][0]);
                    func_0035E8B0(self, car, t - e->times[i][j - 1]);
                    if (j == self->numCars - 1) func_0035E8A0(self, car);
                    else func_0035E8A8(self, car);
                    if (j == 1 && func_0034C190(self, car)->m5B3 == 2)
                        func_0035E8B8(self, self->data.order[i][0], self->data.times[i][j - 1] - t);
                }
            }
            d->current[i] = d->reported[i];
        }
    }
}
