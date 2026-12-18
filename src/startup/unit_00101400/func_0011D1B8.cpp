/* Two 'quick' play-mode launchers on the same screen class (inferred from the mode strings): func_0011D1B8 runs "quick-license" and
 * func_0011D270 runs "quick" (that second copy does not judge here; the matched one is func_0011D270.cpp). Each saves and clears the field at +0xF050, raises the busy flag at +0xDC of the object at +0x6C
 * (func_0011D270 also raises +0xF0), sets up the screen with func_003BC5A8 / func_00387EF0 / gamedata__writeWordAtGlobal0x618840 / gamedata__writeWordAtGlobal0x618844, starts
 * the mode with func_0010FE40, makes the virtual call in slot 87 and then restores everything. Same set-then-restore bracket as
 * func_00119890 ("quick-practice"). The long list of virtual stubs only reproduces the vtable slot numbering. */
#include "types.h"
class DB {
public:
    char pad0[0x64];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
};
class D : public DB {
public:
    char pad1[0x6C - 0x68];
    char *p6c;
    char pad2[0xF050 - 0x70];
    s32 fF050;
};
extern "C" void func_0010FE40(const char *);
extern "C" void gamedata__writeWordAtGlobal0x618840(int);
extern "C" void gamedata__writeWordAtGlobal0x618844(int);
extern "C" void func_00387EF0(void *, int, int);
extern "C" void func_003BC5A8(void *, s32);

extern "C" void func_0011D1B8(D *screen) {
    char *session = screen->p6c;
    s32 saved = screen->fF050;
    screen->fF050 = 0;
    *(s32 *)(session + 0xDC) = 1;
    func_003BC5A8(screen, 0);
    func_00387EF0(screen, 2, 1);
    gamedata__writeWordAtGlobal0x618840((int)screen);
    gamedata__writeWordAtGlobal0x618844(1);
    func_0010FE40("quick-license");
    gamedata__writeWordAtGlobal0x618840(0);
    screen->v87();
    *(s32 *)(session + 0xDC) = 0;
    screen->fF050 = saved;
}

extern "C" void func_0011D270(D *screen) {
    char *session = screen->p6c;
    s32 saved = screen->fF050;
    screen->fF050 = 0;
    *(s32 *)(session + 0xDC) = 1;
    *(s32 *)(session + 0xF0) = 1;
    func_003BC5A8(screen, 1);
    func_00387EF0(screen, 4, 1);
    gamedata__writeWordAtGlobal0x618840((int)screen);
    gamedata__writeWordAtGlobal0x618844(1);
    func_0010FE40("quick");
    gamedata__writeWordAtGlobal0x618840(0);
    screen->v87();
    func_003BC5A8(screen, 0);
    *(s32 *)(session + 0xF0) = 0;
    *(s32 *)(session + 0xDC) = 0;
    screen->fF050 = saved;
}
