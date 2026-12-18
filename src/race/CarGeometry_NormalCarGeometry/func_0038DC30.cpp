/* Fills the active variant of a NormalCarGeometry and selects it. The sub-object at +0x10 is built from sourceA with 0038CFD8 or, when that is
 * null, from sourceB with 0038D088. The kind byte reported by 0038DC18 then decides which block the `implementation` pointer at +0x1C refers to:
 * kind 10 uses the block at +0x0C, kind 15 initialises the block at +0x04 (0038C108) and uses it, anything else uses +0x10. The three block
 * layouts are separate geometry implementations (inferred from the field names); what kinds 10 and 15 mean is purpose unknown. */
struct Info { char pad[2]; unsigned char geometryKind; };
struct Obj {
    char pad0[4];
    char special[8];
    char implementation0C;
    char padD[3];
    char implementation10;
    char pad11[0xB];
    void *implementation;
};

extern "C" void func_0038CFD8(void *, void *, int);
extern "C" void func_0038D088(void *, void *, int);
extern "C" Info *race__adjustArg0By0x10ToReadWordAt0x8(Obj *);
extern "C" void race__writeWordAt0x4(void *, int);

extern "C" void func_0038DC30(Obj *geometry, void *sourceA, void *sourceB, int param) {
    if (sourceA != 0) {
        func_0038CFD8(&geometry->implementation10, sourceA, param);
    } else if (sourceB != 0) {
        func_0038D088(&geometry->implementation10, sourceB, param);
    }
    unsigned char geometryKind = race__adjustArg0By0x10ToReadWordAt0x8(geometry)->geometryKind;
    switch(geometryKind) {
    case 10:
        geometry->implementation = &geometry->implementation0C;
        break;
    case 15: {
        void *special = geometry->special;
        race__writeWordAt0x4(special, param);
        geometry->implementation = special;
        break;
    }
    default:
        geometry->implementation = &geometry->implementation10;
        break;
    }
}
