extern "C" void SystemSoundStop(void *, int);
extern "C" void RaceSoundStop(void *self, int how) {
    SystemSoundStop(self, how);
}
