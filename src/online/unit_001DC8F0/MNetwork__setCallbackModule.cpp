typedef int s32;

extern "C" void mNetwork__initHandleFromCast(s32 *arg0);
extern "C" void mNetworkHandle__destroy(s32 *arg0, s32 arg1);
extern "C" s32 *hModule__initHandleFromCast(s32 *arg0, s32 *arg1);
extern "C" void hModuleHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MNetwork__setCallbackModule(void *context, void *self, s32 argc, s32 *argv) {
    s32 network[4];
    s32 module[4];

    if (argc > 0) {
        if (*argv == 0) {
            mNetwork__initHandleFromCast(network);
            *(s32 *)(network[0] + 0x1BC) = 0;
            mNetworkHandle__destroy(network, 2);
        } else {
            mNetwork__initHandleFromCast(network);
            s32 object = network[0];
            s32 *pm = module;
            hModule__initHandleFromCast(pm, argv);
            *(s32 *)(object + 0x1BC) = *pm;
            hModuleHandle__destroy(pm, 2);
            mNetworkHandle__destroy(network, 2);
        }
    }
}
