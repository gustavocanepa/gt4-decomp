struct Obj {
    int m0;
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void set(int value);
};

/* A handle class named after its destructor (RefHandle__destroy_00273CA0) so that _$_13func_00273CA0
   resolves; its constructor (mMoviePS2__allocateHandle) is called explicitly. */
struct RefHandle__destroy_00273CA0 {
    Obj *p;
    ~RefHandle__destroy_00273CA0();
};

extern "C" void mMoviePS2__allocateHandle(RefHandle__destroy_00273CA0 *h);

/* The result class, named after its constructor so that __13func_0021D810... resolves. */
struct RefHandle__copyRetained_0021D810 {
    int m0;
    RefHandle__copyRetained_0021D810(RefHandle__destroy_00273CA0 *h);
    RefHandle__copyRetained_0021D810(const RefHandle__copyRetained_0021D810 &o);
};

RefHandle__copyRetained_0021D810 func_00218A60(int value)
{
    RefHandle__destroy_00273CA0 h;
    mMoviePS2__allocateHandle(&h);
    h.p->set(value);
    return RefHandle__copyRetained_0021D810(&h);
}
