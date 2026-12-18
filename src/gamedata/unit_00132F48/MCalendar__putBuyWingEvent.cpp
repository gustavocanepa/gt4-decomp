struct Str {
    char *p;
    int length() const { return ((int *)p)[-4]; }
    const char *c_str() const {
        if (length() == 0)
            return "";
        p[length()] = 0;
        return p;
    }
};

struct Data { char pad[0x10]; int id; };

extern "C" void mCalendar__initHandleFromCast(void *self, void *src);
extern "C" void mCalendarHandle__destroy(void *self, int flags);
extern "C" void hString__initHandleFromCast(void *self, void *argv);
extern "C" void hStringHandle__destroy(void *self, int flags);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *rep);
extern "C" void func_0042F408(int id, const char *name);

extern "C" void MCalendar__putBuyWingEvent(void *ret, void *self, int argc, void *argv) {
    if (argc > 0) {
        int buf[4];
        int id;
        mCalendar__initHandleFromCast(buf, self);
        id = ((Data *)buf[0])->id;
        mCalendarHandle__destroy(buf, 2);
        hString__initHandleFromCast(buf, argv);
        func_0042F408(id, adhoc__add0x10ToInput_00314920((void *)buf[0])->c_str());
        hStringHandle__destroy(buf, 2);
    }
}
