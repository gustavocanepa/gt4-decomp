typedef int s32;

extern "C" void releaseLock(s32 arg0);

extern "C" void gamedata__forwardWordAt0x0ToReleaseLock(s32 *arg0) {
    releaseLock(*arg0);
}
