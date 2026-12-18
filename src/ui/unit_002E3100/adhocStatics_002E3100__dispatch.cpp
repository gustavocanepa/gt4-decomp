/*
 * Static initialisation and destruction of a ui translation unit (gcc's
 * __static_initialization_and_destruction_0, inferred): the 72 ids of the shared header
 * (0..0x47), the unit's registration with adhoc__initClassRegistration (callbacks mSwitchActor__createScriptClass/2150/2178),
 * then ten RGBA colours built with func_00203148 and destroyed in reverse order with
 * ui__destroyAndDeleteIfOwned.
 *
 * The unit has one more destruction statement whose code does not survive optimisation; it still
 * decides which statement's 0xFFFF register cse keeps for the last priority test (the second
 * `ori $s1, 0xFFFF`), so it is kept here as a call to a const function whose value is unused,
 * which flow deletes after cse (inferred: what the original statement was is unknown).
 */
#include "types.h"

struct BuiltinSymbol { s32 id; };
static inline void initBuiltinSymbol(BuiltinSymbol *const self, s32 id) { self->id = id; }

struct Color { f32 r; f32 g; f32 b; f32 a; };

extern "C" BuiltinSymbol HSymbol__OP_NOT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_NE_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_MOD_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_AND_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_ANDAND_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_CALL_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_MUL_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_POW_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_ADD_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_PRE_INCREMENT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_UPLUS_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_SUB_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_PRE_DECREMENT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_UMINUS_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_DIV_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_LT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_LSHIFT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_LE_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_EQ_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_GT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_GE_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_RSHIFT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_POST_INCREMENT_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_POST_DECREMENT_002E3100;
extern "C" BuiltinSymbol HSymbol__Array_002E3100;
extern "C" BuiltinSymbol HSymbol__ARGV_002E3100;
extern "C" BuiltinSymbol HSymbol__LOAD_PATH_002E3100;
extern "C" BuiltinSymbol HSymbol__Object_002E3100;
extern "C" BuiltinSymbol HSymbol__System_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_ELEM_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_XOR_002E3100;
extern "C" BuiltinSymbol HSymbol__special_FILE_002E3100;
extern "C" BuiltinSymbol HSymbol__special_LINE_002E3100;
extern "C" BuiltinSymbol HSymbol__special_block_002E3100;
extern "C" BuiltinSymbol HSymbol__special_init_002E3100;
extern "C" BuiltinSymbol HSymbol__special_new_002E3100;
extern "C" BuiltinSymbol HSymbol__attribute_002E3100;
extern "C" BuiltinSymbol HSymbol__break_002E3100;
extern "C" BuiltinSymbol HSymbol__case_002E3100;
extern "C" BuiltinSymbol HSymbol__catch_002E3100;
extern "C" BuiltinSymbol HSymbol__class_002E3100;
extern "C" BuiltinSymbol HSymbol__coerce_002E3100;
extern "C" BuiltinSymbol HSymbol__continue_002E3100;
extern "C" BuiltinSymbol HSymbol__default_002E3100;
extern "C" BuiltinSymbol HSymbol__do_002E3100;
extern "C" BuiltinSymbol HSymbol__else_002E3100;
extern "C" BuiltinSymbol HSymbol__for_002E3100;
extern "C" BuiltinSymbol HSymbol__function_002E3100;
extern "C" BuiltinSymbol HSymbol__if_002E3100;
extern "C" BuiltinSymbol HSymbol__import_002E3100;
extern "C" BuiltinSymbol HSymbol__isInstanceOf_002E3100;
extern "C" BuiltinSymbol HSymbol__main_002E3100;
extern "C" BuiltinSymbol HSymbol__method_002E3100;
extern "C" BuiltinSymbol HSymbol__module_002E3100;
extern "C" BuiltinSymbol HSymbol__new_002E3100;
extern "C" BuiltinSymbol HSymbol__nil_002E3100;
extern "C" BuiltinSymbol HSymbol__pr_002E3100;
extern "C" BuiltinSymbol HSymbol__require_002E3100;
extern "C" BuiltinSymbol HSymbol__return_002E3100;
extern "C" BuiltinSymbol HSymbol__run_002E3100;
extern "C" BuiltinSymbol HSymbol__self_002E3100;
extern "C" BuiltinSymbol HSymbol__static_002E3100;
extern "C" BuiltinSymbol HSymbol__stop_002E3100;
extern "C" BuiltinSymbol HSymbol__switch_002E3100;
extern "C" BuiltinSymbol HSymbol__throw_002E3100;
extern "C" BuiltinSymbol HSymbol__try_002E3100;
extern "C" BuiltinSymbol HSymbol__undef_002E3100;
extern "C" BuiltinSymbol HSymbol__auto_002E3100;
extern "C" BuiltinSymbol HSymbol__while_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_OR_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_OROR_002E3100;
extern "C" BuiltinSymbol HSymbol__OP_INVERT_002E3100;

extern "C" Color D_0083B618;
extern "C" Color D_0083B628;
extern "C" Color D_0083B638;
extern "C" Color D_0083B648;
extern "C" Color D_0083B658;
extern "C" Color D_0083B668;
extern "C" Color D_0083B678;
extern "C" Color D_0083B688;
extern "C" Color D_0083B698;
extern "C" Color D_0083B6A8;

extern "C" char D_00619A80[];
extern "C" char D_0069D0A0[];

extern "C" void mSwitchActor__createScriptClass(void);
extern "C" void mSwitchActor__registerScriptClass(void);
extern "C" void mSwitchActor__clearScriptClass(void);
extern "C" void adhoc__initClassRegistration(void *info, void *name, s32 size, void (*init)(void), void (*start)(void),
                              void (*finish)(void));
extern "C" void func_00203148(Color *self, f32 r, f32 g, f32 b, f32 a);
extern "C" void ui__destroyAndDeleteIfOwned(Color *self, s32 flags);
extern "C" s32 released(void *self, s32 flags) __attribute__((const));

extern "C" void adhocStatics_002E3100__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NOT_002E3100, 0x0);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NE_002E3100, 0x1);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MOD_002E3100, 0x2);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_AND_002E3100, 0x3);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ANDAND_002E3100, 0x4);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_CALL_002E3100, 0x5);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MUL_002E3100, 0x6);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POW_002E3100, 0x7);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ADD_002E3100, 0x8);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_INCREMENT_002E3100, 0x9);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UPLUS_002E3100, 0xa);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_SUB_002E3100, 0xb);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_DECREMENT_002E3100, 0xc);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UMINUS_002E3100, 0xd);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_DIV_002E3100, 0xe);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LT_002E3100, 0xf);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LSHIFT_002E3100, 0x10);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LE_002E3100, 0x11);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_EQ_002E3100, 0x12);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GT_002E3100, 0x13);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GE_002E3100, 0x14);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_RSHIFT_002E3100, 0x15);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_INCREMENT_002E3100, 0x16);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_DECREMENT_002E3100, 0x17);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Array_002E3100, 0x18);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__ARGV_002E3100, 0x19);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__LOAD_PATH_002E3100, 0x1a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Object_002E3100, 0x1b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__System_002E3100, 0x1c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ELEM_002E3100, 0x1d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_XOR_002E3100, 0x1e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_FILE_002E3100, 0x1f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_LINE_002E3100, 0x20);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_block_002E3100, 0x21);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_init_002E3100, 0x22);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_new_002E3100, 0x23);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__attribute_002E3100, 0x24);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__break_002E3100, 0x25);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__case_002E3100, 0x26);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__catch_002E3100, 0x27);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__class_002E3100, 0x28);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__coerce_002E3100, 0x29);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__continue_002E3100, 0x2a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__default_002E3100, 0x2b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__do_002E3100, 0x2c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__else_002E3100, 0x2d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__for_002E3100, 0x2e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__function_002E3100, 0x2f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__if_002E3100, 0x30);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__import_002E3100, 0x31);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__isInstanceOf_002E3100, 0x32);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__main_002E3100, 0x33);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__method_002E3100, 0x34);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__module_002E3100, 0x35);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__new_002E3100, 0x36);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__nil_002E3100, 0x37);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__pr_002E3100, 0x38);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__require_002E3100, 0x39);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__return_002E3100, 0x3a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__run_002E3100, 0x3b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__self_002E3100, 0x3c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__static_002E3100, 0x3d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__stop_002E3100, 0x3e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__switch_002E3100, 0x3f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__throw_002E3100, 0x40);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__try_002E3100, 0x41);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__undef_002E3100, 0x42);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__auto_002E3100, 0x43);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__while_002E3100, 0x44);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OR_002E3100, 0x45);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OROR_002E3100, 0x46);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_INVERT_002E3100, 0x47);
    if (priority == 0xFFFF && initialize == 1)
        adhoc__initClassRegistration(D_00619A80, D_0069D0A0, 0x44, mSwitchActor__createScriptClass, mSwitchActor__registerScriptClass, mSwitchActor__clearScriptClass);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B618, 1.0f, 1.0f, 1.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B628, 1.0f, 1.0f, 1.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B638, 0x1.cdd2fp-1f, 0x1.0d013ap-1f, 0.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B648, 0.5f, 0.5f, 0.5f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B658, 0.0f, 0.0f, 0.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B668, 1.0f, 1.0f, 1.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B678, 0x1.cdd2fp-2f, 0x1.0d013ap-2f, 0.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B688, 0.25f, 0.25f, 0.25f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B698, 0.0f, 0.0f, 0.0f, 1.0f);
    if (priority == 0xFFFF && initialize == 1) func_00203148(&D_0083B6A8, 0.5f, 0.5f, 0.5f, 1.0f);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B6A8, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B698, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B688, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B678, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B668, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B658, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B648, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B638, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B628, 2);
    if (priority == 0xFFFF && initialize == 0) ui__destroyAndDeleteIfOwned(&D_0083B618, 2);
    if (priority == 0xFFFF && initialize == 0) released(D_00619A80, 2);
}
