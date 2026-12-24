/* Typed forwarding wrapper for the UTF-16 buffer used by func_004B4A60. */
struct Obj;
extern "C" void func_004B4A60(Obj *, unsigned short *, int, int) throw();
extern "C" void func_004B4CA0(Obj *obj, unsigned short *dst, int size) throw() {
    func_004B4A60(obj, dst, size, 1);
}
