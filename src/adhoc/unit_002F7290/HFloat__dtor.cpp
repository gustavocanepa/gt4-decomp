extern "C" void RefHandle__destroy_00309378(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void HFloat__dtor(void *self, int deleteFlags) {
    RefHandle__destroy_00309378(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
