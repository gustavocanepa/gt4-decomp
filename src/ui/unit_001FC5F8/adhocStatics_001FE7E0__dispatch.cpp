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
extern BuiltinSymbol HSymbol__OP_NOT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_NE_001FE7E0;
extern BuiltinSymbol HSymbol__OP_MOD_001FE7E0;
extern BuiltinSymbol HSymbol__OP_AND_001FE7E0;
extern BuiltinSymbol HSymbol__OP_ANDAND_001FE7E0;
extern BuiltinSymbol HSymbol__OP_CALL_001FE7E0;
extern BuiltinSymbol HSymbol__OP_MUL_001FE7E0;
extern BuiltinSymbol HSymbol__OP_POW_001FE7E0;
extern BuiltinSymbol HSymbol__OP_ADD_001FE7E0;
extern BuiltinSymbol HSymbol__OP_PRE_INCREMENT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_UPLUS_001FE7E0;
extern BuiltinSymbol HSymbol__OP_SUB_001FE7E0;
extern BuiltinSymbol HSymbol__OP_PRE_DECREMENT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_UMINUS_001FE7E0;
extern BuiltinSymbol HSymbol__OP_DIV_001FE7E0;
extern BuiltinSymbol HSymbol__OP_LT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_LSHIFT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_LE_001FE7E0;
extern BuiltinSymbol HSymbol__OP_EQ_001FE7E0;
extern BuiltinSymbol HSymbol__OP_GT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_GE_001FE7E0;
extern BuiltinSymbol HSymbol__OP_RSHIFT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_POST_INCREMENT_001FE7E0;
extern BuiltinSymbol HSymbol__OP_POST_DECREMENT_001FE7E0;
extern BuiltinSymbol HSymbol__Array_001FE7E0;
extern BuiltinSymbol HSymbol__ARGV_001FE7E0;
extern BuiltinSymbol HSymbol__LOAD_PATH_001FE7E0;
extern BuiltinSymbol HSymbol__Object_001FE7E0;
extern BuiltinSymbol HSymbol__System_001FE7E0;
extern BuiltinSymbol HSymbol__OP_ELEM_001FE7E0;
extern BuiltinSymbol HSymbol__OP_XOR_001FE7E0;
extern BuiltinSymbol HSymbol__special_FILE_001FE7E0;
extern BuiltinSymbol HSymbol__special_LINE_001FE7E0;
extern BuiltinSymbol HSymbol__special_block_001FE7E0;
extern BuiltinSymbol HSymbol__special_init_001FE7E0;
extern BuiltinSymbol HSymbol__special_new_001FE7E0;
extern BuiltinSymbol HSymbol__attribute_001FE7E0;
extern BuiltinSymbol HSymbol__break_001FE7E0;
extern BuiltinSymbol HSymbol__case_001FE7E0;
extern BuiltinSymbol HSymbol__catch_001FE7E0;
extern BuiltinSymbol HSymbol__class_001FE7E0;
extern BuiltinSymbol HSymbol__coerce_001FE7E0;
extern BuiltinSymbol HSymbol__continue_001FE7E0;
extern BuiltinSymbol HSymbol__default_001FE7E0;
extern BuiltinSymbol HSymbol__do_001FE7E0;
extern BuiltinSymbol HSymbol__else_001FE7E0;
extern BuiltinSymbol HSymbol__for_001FE7E0;
extern BuiltinSymbol HSymbol__function_001FE7E0;
extern BuiltinSymbol HSymbol__if_001FE7E0;
extern BuiltinSymbol HSymbol__import_001FE7E0;
extern BuiltinSymbol HSymbol__isInstanceOf_001FE7E0;
extern BuiltinSymbol HSymbol__main_001FE7E0;
extern BuiltinSymbol HSymbol__method_001FE7E0;
extern BuiltinSymbol HSymbol__module_001FE7E0;
extern BuiltinSymbol HSymbol__new_001FE7E0;
extern BuiltinSymbol HSymbol__nil_001FE7E0;
extern BuiltinSymbol HSymbol__pr_001FE7E0;
extern BuiltinSymbol HSymbol__require_001FE7E0;
extern BuiltinSymbol HSymbol__return_001FE7E0;
extern BuiltinSymbol HSymbol__run_001FE7E0;
extern BuiltinSymbol HSymbol__self_001FE7E0;
extern BuiltinSymbol HSymbol__static_001FE7E0;
extern BuiltinSymbol HSymbol__stop_001FE7E0;
extern BuiltinSymbol HSymbol__switch_001FE7E0;
extern BuiltinSymbol HSymbol__throw_001FE7E0;
extern BuiltinSymbol HSymbol__try_001FE7E0;
extern BuiltinSymbol HSymbol__undef_001FE7E0;
extern BuiltinSymbol HSymbol__auto_001FE7E0;
extern BuiltinSymbol HSymbol__while_001FE7E0;
extern BuiltinSymbol HSymbol__OP_OR_001FE7E0;
extern BuiltinSymbol HSymbol__OP_OROR_001FE7E0;
extern BuiltinSymbol HSymbol__OP_INVERT_001FE7E0;
extern char D_00618E40[];
extern "C" void func_001FD2A8(void *);
extern "C" void func_001FD2F8(void *, s32) throw();

extern "C" s32 released(void *self, s32 flags) __attribute__((const));
extern "C" void adhocStatics_001FE7E0__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NOT_001FE7E0, 0x0);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_NE_001FE7E0, 0x1);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MOD_001FE7E0, 0x2);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_AND_001FE7E0, 0x3);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ANDAND_001FE7E0, 0x4);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_CALL_001FE7E0, 0x5);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_MUL_001FE7E0, 0x6);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POW_001FE7E0, 0x7);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ADD_001FE7E0, 0x8);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_INCREMENT_001FE7E0, 0x9);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UPLUS_001FE7E0, 0xa);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_SUB_001FE7E0, 0xb);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_PRE_DECREMENT_001FE7E0, 0xc);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_UMINUS_001FE7E0, 0xd);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_DIV_001FE7E0, 0xe);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LT_001FE7E0, 0xf);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LSHIFT_001FE7E0, 0x10);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_LE_001FE7E0, 0x11);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_EQ_001FE7E0, 0x12);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GT_001FE7E0, 0x13);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_GE_001FE7E0, 0x14);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_RSHIFT_001FE7E0, 0x15);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_INCREMENT_001FE7E0, 0x16);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_POST_DECREMENT_001FE7E0, 0x17);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Array_001FE7E0, 0x18);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__ARGV_001FE7E0, 0x19);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__LOAD_PATH_001FE7E0, 0x1a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__Object_001FE7E0, 0x1b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__System_001FE7E0, 0x1c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_ELEM_001FE7E0, 0x1d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_XOR_001FE7E0, 0x1e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_FILE_001FE7E0, 0x1f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_LINE_001FE7E0, 0x20);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_block_001FE7E0, 0x21);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_init_001FE7E0, 0x22);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__special_new_001FE7E0, 0x23);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__attribute_001FE7E0, 0x24);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__break_001FE7E0, 0x25);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__case_001FE7E0, 0x26);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__catch_001FE7E0, 0x27);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__class_001FE7E0, 0x28);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__coerce_001FE7E0, 0x29);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__continue_001FE7E0, 0x2a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__default_001FE7E0, 0x2b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__do_001FE7E0, 0x2c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__else_001FE7E0, 0x2d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__for_001FE7E0, 0x2e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__function_001FE7E0, 0x2f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__if_001FE7E0, 0x30);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__import_001FE7E0, 0x31);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__isInstanceOf_001FE7E0, 0x32);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__main_001FE7E0, 0x33);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__method_001FE7E0, 0x34);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__module_001FE7E0, 0x35);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__new_001FE7E0, 0x36);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__nil_001FE7E0, 0x37);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__pr_001FE7E0, 0x38);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__require_001FE7E0, 0x39);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__return_001FE7E0, 0x3a);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__run_001FE7E0, 0x3b);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__self_001FE7E0, 0x3c);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__static_001FE7E0, 0x3d);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__stop_001FE7E0, 0x3e);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__switch_001FE7E0, 0x3f);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__throw_001FE7E0, 0x40);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__try_001FE7E0, 0x41);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__undef_001FE7E0, 0x42);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__auto_001FE7E0, 0x43);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__while_001FE7E0, 0x44);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OR_001FE7E0, 0x45);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_OROR_001FE7E0, 0x46);
    if (priority == 0xFFFF && initialize == 1) initBuiltinSymbol(&HSymbol__OP_INVERT_001FE7E0, 0x47);
    if (priority == 0xFFFF && initialize == 1) func_001FD2A8(D_00618E40);
    if (priority == 0xFFFF && initialize == 0) func_001FD2F8(D_00618E40, 0x2);
    if (priority == 0xFFFF && initialize == 0) released((void *)&D_00618E40, 2);
}
