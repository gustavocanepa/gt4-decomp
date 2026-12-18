extern int race__passAddress0x6A5E10AsArg2(int, int);

int runtime__passZeroAsArg1ToPassAddress0x6A5E10AsArg2(int arg) {
    int b = 0;
    return race__passAddress0x6A5E10AsArg2(arg, b);
}
