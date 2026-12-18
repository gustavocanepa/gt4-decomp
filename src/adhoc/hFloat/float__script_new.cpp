extern "C" void adhoc__boxFloat(void *v, float f);
extern "C" void HFloat__dtor(void *v, int in_chrg);
extern "C" void RefCounter__retain(void *obj);
extern "C" void RefCounter__release(void *obj);

/* Reference-counted script float value handle. */
struct Handle {
    void *p;
    int pad[3];
    void assign(const Handle &o)
    {
        if (this != &o) {
            void *np = o.p;
            if (np)
                RefCounter__retain(np);
            if (p)
                RefCounter__release(p);
            p = np;
        }
    }
};

extern "C" void float__script_new(Handle *h)
{
    Handle tmp;
    adhoc__boxFloat(&tmp, 0.0f);
    h->assign(tmp);
    HFloat__dtor(&tmp, 2);
}
