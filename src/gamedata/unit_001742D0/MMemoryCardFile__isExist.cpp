/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef long s64;
typedef float f32;

struct Flags { char pad[0x48]; unsigned short unused : 2; unsigned short flag : 1; };

static inline u16 get_flag(Flags *p) { return p->flag; }

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void * mMemoryCardFile__initHandleFromCast(void *) throw();
extern "C" void * mMemoryCardManager__initHandleFromCast(void *, void *);
extern "C" s32 func_001CC528(s32, s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mMemoryCardManagerHandle__destroy(void *, s32);
extern "C" void mMemoryCardFileHandle__destroy(void *, s32) throw();

extern "C" void MMemoryCardFile__isExist(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mMemoryCardFile__initHandleFromCast(buf0);
        p_s3 = buf1;
        mMemoryCardManager__initHandleFromCast(p_s3, arg3);
        t1 = func_001CC528(*(s32 *)((char *)buf0[0] + 0x10), *(s32 *)((char *)*p_s3 + 0x1c));
        s32 result = -1;
        if (t1 != 0) {
            s16 flag = get_flag((Flags *)*(s32 *)((char *)buf0[0] + 0x10));
            result = flag != 0;
        }
        p_s1 = buf2;
        adhoc__boxInt(p_s1, result);
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        mMemoryCardManagerHandle__destroy(p_s3, 0x2);
        mMemoryCardFileHandle__destroy(buf0, 0x2);
    }
}
