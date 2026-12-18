extern char SDDRV__VoiceSystem__master_;

extern "C" void func_0055DE50(void *a0);

extern "C" void unitStatics_0055D3B0__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_0055DE50(&SDDRV__VoiceSystem__master_);
    }
}
