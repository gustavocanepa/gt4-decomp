extern "C" int func_005AED18(unsigned int microseconds);

/* Delays the calling thread. */
extern "C" void func_00578B10(int microseconds)
{
    func_005AED18(microseconds);
}
