struct Sub_00395C68 { char pad[4]; };
struct Obj_00395C68 { char pad[0x1C]; Sub_00395C68 sub; };

extern "C" Sub_00395C68 *race__add0x1CToInput(Obj_00395C68 *arg0) {
    return &arg0->sub;
}
