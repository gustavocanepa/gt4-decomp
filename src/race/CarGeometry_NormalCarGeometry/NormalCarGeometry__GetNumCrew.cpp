struct GeometryInfo {
    unsigned char pad[2];
    unsigned char kind;
    unsigned char variant;
};

extern "C" GeometryInfo *race__readWordAt0x8_0038D0B8(void *);

extern "C" int NormalCarGeometry__GetNumCrew(void *arg0) {
    if (race__readWordAt0x8_0038D0B8(arg0)->kind == 0) return 0;
    switch (race__readWordAt0x8_0038D0B8(arg0)->variant) {
    case 0: return 1;
    case 1: return 2;
    default: return 0;
    }
}
