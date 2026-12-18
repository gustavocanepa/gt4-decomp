extern int pglTaggedAllocate(int, int);

int network__passZeroAsArg1ToPglTaggedAllocate(int arg) {
    int b = 0;
    return pglTaggedAllocate(arg, b);
}
