/* compiler: ee-gcc2.9-991111 */
typedef unsigned int u32;
struct Area { int p0; int addr; int name; u32 align; };
extern int func_0058B248(int, struct Area *);
extern int func_0058B138(int, int, u32);
extern int func_0058B178(u32);

int func_005898C0(int id, struct Area *a, int mode, u32 size, int *err) __attribute__((register_precision (s0, 128)));
int func_005898C0(int id, struct Area *a, int mode, u32 size, int *err)
{
    int type;
    u32 align;
    u32 unit;
    int r;
    int name;
    int ok = 1;

    type = func_0058B248(id, a);
    if (type == 1) {
        mode = 2;
        size = a->addr;
        align = 0;
    } else if (type == 2) {
        unit = a->align;
        align = unit;
        switch (mode) {
        case 0:
            mode = 4;
            break;
        case 1:
            mode = 5;
            break;
        case 4:
        case 5:
            align = size;
            if (size % unit != 0) {
                *err = 0x8105000E;
                return 0;
            }
            break;
        case 2:
            if (size % align != 0) {
                *err = 0x8105000E;
                return 0;
            }
            break;
        default:
            *err = 0x81050016;
            return 0;
        }
    } else {
        *err = 0x8105902C;
        return 0;
    }
    name = a->name;
    if (mode != 2) {
        r = func_0058B138(mode, name, align);
        a->addr = r;
        if (r == 0) {
            *err = 0x8105000C;
            return 0;
        }
        return ok;
    }
    r = func_0058B178(size);
    if (r == 0) {
        if (size == 0) {
            *err = 0x8105000E;
            return 0;
        }
        a->addr = size;
        return 0x21;
    }
    if ((u32)(r - 1) < 2 || func_0058B138(2, a->name, size) == 0) {
        *err = 0x8105902E;
        return 0;
    }
    a->addr = size;
    return ok;
}
