/* A destructor with an empty body (gcc 2.96 ABI: the second argument is the in-charge flag; bit 0
   asks for the storage to be freed with the game's operator delete, func_005C1628). */
extern "C" void func_005C1628(void *);

struct Obj {
    ~Obj() __asm__("func_0060F4D8");
    static void operator delete(void *p) { func_005C1628(p); }
};

Obj::~Obj() {}
