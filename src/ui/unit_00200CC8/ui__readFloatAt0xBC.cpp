struct Obj {
    char pad[0xBC];
    float unkBC;
};

extern "C" float ui__readFloatAt0xBC(struct Obj *object) {
    return object->unkBC;
}
