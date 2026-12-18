extern "C" void AutomaticFader__update(void *arg0);

extern "C" void RaceMusicDisplay__adjustArg0By0x28ToAutomaticFader_update(char *arg0) {
    AutomaticFader__update(arg0 + 0x28);
}
