/* The out-of-line destructor of a class with nothing to destroy: gcc 2.96 emits only the
   deleting part (`if (__in_chrg & 1) func_005C1628(this)`). The class name is not known. */
struct Object {
    ~Object();
};

Object::~Object()
{
}
