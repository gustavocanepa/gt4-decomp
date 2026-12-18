struct Str { char *p; int length() const { return ((int *)p)[-4]; } };
struct Data { char pad[0x10]; int id; };
struct VEntry { short delta, index; int (*fn)(void *); };
struct VObj { char pad[4]; void *vtable; };
extern "C" void mCalendar__initHandleFromCast(void *, void *);
extern "C" void mCalendarHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *);
extern "C" void func_0042F1B8(int, const char *, int, int);
extern "C" char D_0068EAD8[];
static inline const char *get_name(Str *s) {
  if (s->length() == 0) return D_0068EAD8;
  s->p[s->length()] = 0;
  return s->p;
}
static inline int get_value(void *argv) {
  VObj *obj = *(VObj **)((char *)argv + 4);
  VEntry *e = (VEntry *)((char *)obj->vtable + 0x58);
  return e->fn((char *)obj + e->delta);
}
extern "C" void MCalendar__putBuyTradeCarEvent(void *ret, void *self, int argc, void *argv) {
  if (argc > 0) {
    int buf[4];
    int id;
    mCalendar__initHandleFromCast(buf, self);
    id = ((Data *)buf[0])->id;
    mCalendarHandle__destroy(buf, 2);
    hString__initHandleFromCast(buf, argv);
    func_0042F1B8(id, get_name(adhoc__add0x10ToInput_00314920((void *)buf[0])), argc < 2 ? 0 : get_value(argv), 3);
    hStringHandle__destroy(buf, 2);
  }
}
