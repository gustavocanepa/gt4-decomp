/*
 * Static initialisation and destruction of a translation unit (gcc's
 * __static_initialization_and_destruction_0, inferred): the 72 ids of the shared header (0..0x47),
 * one global with a constructor and destructor.
 *
 * The unit has one more destruction statement whose code does not survive optimisation; it
 * still decides the delay slot of the object-0x40 test (which 0xFFFF register cse keeps), so it
 * is kept as a call to a const function whose value is unused, which flow deletes after cse
 * (inferred: what the original statement was is unknown; see adhocStatics_002E3100__dispatch).
 */
#include "types.h"
struct BuiltinSymbol { s32 id; };
static inline void initBuiltinSymbol(BuiltinSymbol *const self, s32 id) { self->id = id; }
extern BuiltinSymbol HSymbol__OP_NOT_002B7998;
extern BuiltinSymbol HSymbol__OP_NE_002B7998;
extern BuiltinSymbol HSymbol__OP_MOD_002B7998;
extern BuiltinSymbol HSymbol__OP_AND_002B7998;
extern BuiltinSymbol HSymbol__OP_ANDAND_002B7998;
extern BuiltinSymbol HSymbol__OP_CALL_002B7998;
extern BuiltinSymbol HSymbol__OP_MUL_002B7998;
extern BuiltinSymbol HSymbol__OP_POW_002B7998;
extern BuiltinSymbol HSymbol__OP_ADD_002B7998;
extern BuiltinSymbol HSymbol__OP_PRE_INCREMENT_002B7998;
extern BuiltinSymbol HSymbol__OP_UPLUS_002B7998;
extern BuiltinSymbol HSymbol__OP_SUB_002B7998;
extern BuiltinSymbol HSymbol__OP_PRE_DECREMENT_002B7998;
extern BuiltinSymbol HSymbol__OP_UMINUS_002B7998;
extern BuiltinSymbol HSymbol__OP_DIV_002B7998;
extern BuiltinSymbol HSymbol__OP_LT_002B7998;
extern BuiltinSymbol HSymbol__OP_LSHIFT_002B7998;
extern BuiltinSymbol HSymbol__OP_LE_002B7998;
extern BuiltinSymbol HSymbol__OP_EQ_002B7998;
extern BuiltinSymbol HSymbol__OP_GT_002B7998;
extern BuiltinSymbol HSymbol__OP_GE_002B7998;
extern BuiltinSymbol HSymbol__OP_RSHIFT_002B7998;
extern BuiltinSymbol HSymbol__OP_POST_INCREMENT_002B7998;
extern BuiltinSymbol HSymbol__OP_POST_DECREMENT_002B7998;
extern BuiltinSymbol HSymbol__Array_002B7998;
extern BuiltinSymbol HSymbol__ARGV_002B7998;
extern BuiltinSymbol HSymbol__LOAD_PATH_002B7998;
extern BuiltinSymbol HSymbol__Object_002B7998;
extern BuiltinSymbol HSymbol__System_002B7998;
extern BuiltinSymbol HSymbol__OP_ELEM_002B7998;
extern BuiltinSymbol HSymbol__OP_XOR_002B7998;
extern BuiltinSymbol HSymbol__special_FILE_002B7998;
extern BuiltinSymbol HSymbol__special_LINE_002B7998;
extern BuiltinSymbol HSymbol__special_block_002B7998;
extern BuiltinSymbol HSymbol__special_init_002B7998;
extern BuiltinSymbol HSymbol__special_new_002B7998;
extern BuiltinSymbol HSymbol__attribute_002B7998;
extern BuiltinSymbol HSymbol__break_002B7998;
extern BuiltinSymbol HSymbol__case_002B7998;
extern BuiltinSymbol HSymbol__catch_002B7998;
extern BuiltinSymbol HSymbol__class_002B7998;
extern BuiltinSymbol HSymbol__coerce_002B7998;
extern BuiltinSymbol HSymbol__continue_002B7998;
extern BuiltinSymbol HSymbol__default_002B7998;
extern BuiltinSymbol HSymbol__do_002B7998;
extern BuiltinSymbol HSymbol__else_002B7998;
extern BuiltinSymbol HSymbol__for_002B7998;
extern BuiltinSymbol HSymbol__function_002B7998;
extern BuiltinSymbol HSymbol__if_002B7998;
extern BuiltinSymbol HSymbol__import_002B7998;
extern BuiltinSymbol HSymbol__isInstanceOf_002B7998;
extern BuiltinSymbol HSymbol__main_002B7998;
extern BuiltinSymbol HSymbol__method_002B7998;
extern BuiltinSymbol HSymbol__module_002B7998;
extern BuiltinSymbol HSymbol__new_002B7998;
extern BuiltinSymbol HSymbol__nil_002B7998;
extern BuiltinSymbol HSymbol__pr_002B7998;
extern BuiltinSymbol HSymbol__require_002B7998;
extern BuiltinSymbol HSymbol__return_002B7998;
extern BuiltinSymbol HSymbol__run_002B7998;
extern BuiltinSymbol HSymbol__self_002B7998;
extern BuiltinSymbol HSymbol__static_002B7998;
extern BuiltinSymbol HSymbol__stop_002B7998;
extern BuiltinSymbol HSymbol__switch_002B7998;
extern BuiltinSymbol HSymbol__throw_002B7998;
extern BuiltinSymbol HSymbol__try_002B7998;
extern BuiltinSymbol HSymbol__undef_002B7998;
extern BuiltinSymbol HSymbol__auto_002B7998;
extern BuiltinSymbol HSymbol__while_002B7998;
extern BuiltinSymbol HSymbol__OP_OR_002B7998;
extern BuiltinSymbol HSymbol__OP_OROR_002B7998;
extern BuiltinSymbol HSymbol__OP_INVERT_002B7998;
extern char D_008386A8[];
extern "C" void func_00574D78(void *);
extern "C" void func_00574DA8(void *, s32);

extern "C" s32 released(void *self, s32 flags) __attribute__((const));
extern "C" void adhocStatics_002B7998__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NOT_002B7998, 0x0);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NE_002B7998, 0x1);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MOD_002B7998, 0x2);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_AND_002B7998, 0x3);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ANDAND_002B7998, 0x4);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_CALL_002B7998, 0x5);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MUL_002B7998, 0x6);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POW_002B7998, 0x7);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ADD_002B7998, 0x8);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_INCREMENT_002B7998, 0x9);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UPLUS_002B7998, 0xa);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_SUB_002B7998, 0xb);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_DECREMENT_002B7998, 0xc);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UMINUS_002B7998, 0xd);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_DIV_002B7998, 0xe);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LT_002B7998, 0xf);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LSHIFT_002B7998, 0x10);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LE_002B7998, 0x11);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_EQ_002B7998, 0x12);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GT_002B7998, 0x13);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GE_002B7998, 0x14);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_RSHIFT_002B7998, 0x15);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_INCREMENT_002B7998, 0x16);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_DECREMENT_002B7998, 0x17);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Array_002B7998, 0x18);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__ARGV_002B7998, 0x19);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__LOAD_PATH_002B7998, 0x1a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Object_002B7998, 0x1b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__System_002B7998, 0x1c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ELEM_002B7998, 0x1d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_XOR_002B7998, 0x1e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_FILE_002B7998, 0x1f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_LINE_002B7998, 0x20);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_block_002B7998, 0x21);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_init_002B7998, 0x22);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_new_002B7998, 0x23);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__attribute_002B7998, 0x24);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__break_002B7998, 0x25);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__case_002B7998, 0x26);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__catch_002B7998, 0x27);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__class_002B7998, 0x28);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__coerce_002B7998, 0x29);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__continue_002B7998, 0x2a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__default_002B7998, 0x2b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__do_002B7998, 0x2c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__else_002B7998, 0x2d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__for_002B7998, 0x2e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__function_002B7998, 0x2f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__if_002B7998, 0x30);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__import_002B7998, 0x31);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__isInstanceOf_002B7998, 0x32);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__main_002B7998, 0x33);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__method_002B7998, 0x34);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__module_002B7998, 0x35);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__new_002B7998, 0x36);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__nil_002B7998, 0x37);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__pr_002B7998, 0x38);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__require_002B7998, 0x39);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__return_002B7998, 0x3a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__run_002B7998, 0x3b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__self_002B7998, 0x3c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__static_002B7998, 0x3d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__stop_002B7998, 0x3e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__switch_002B7998, 0x3f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__throw_002B7998, 0x40);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__try_002B7998, 0x41);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__undef_002B7998, 0x42);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__auto_002B7998, 0x43);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__while_002B7998, 0x44);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OR_002B7998, 0x45);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OROR_002B7998, 0x46);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_INVERT_002B7998, 0x47);
    if (priority == 0xFFFF && initialize == 1) func_00574D78(D_008386A8);
    if (priority == 0xFFFF && initialize == 0) func_00574DA8(D_008386A8, 0x2);
    if (priority == 0xFFFF && initialize == 0) released((void *)&D_008386A8, 2);
}
