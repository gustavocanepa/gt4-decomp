/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" int ui__readWordAt0xC0_00238F58(void *);
extern "C" int func_00238B28(void *self, int key) {
    if (ui__readWordAt0xC0_00238F58(self)) {
        switch (key) {
        case 0xFEE5:
        case 0xFEE7:
        case 0xFF53:
        case 0xFF98: return 1;
        default: return 0;
        }
    } else {
        switch (key) {
        case 0xFEE6:
        case 0xFEE7:
        case 0xFF54:
        case 0xFF99: return 1;
        default: return 0;
        }
    }
}
