extern "C" void SePlayer__Stop(void *, int);
extern "C" void SystemSoundStop(void *self, int how) {
    SePlayer__Stop(self, how);
}
