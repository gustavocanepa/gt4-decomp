extern "C" void AutomaticFader__reset(void *arg0);

extern "C" void runtime__adjustArg0By0x28ToAutomaticFader_reset(char *arg0) {
    AutomaticFader__reset(arg0 + 0x28);
}
