struct Obj {
    int pos;
    int f4;
    int size;
    int busy;
};

extern "C" bool libstream__return1_0057CE78(Obj *o, int pos);

extern "C" bool func_0057CEC8(Obj *o) {
    if (o->busy != 0) {
        return false;
    }
    int next = o->pos + 1;
    if (next >= o->size) {
        return true;
    }
    return !libstream__return1_0057CE78(o, next);
}
