/* gcc-unwind gcc snapshot 2000-10-03: old_find_exception_handler, find_exception_handler, get_reg_addr, copy_reg, next_stack_level, func_005BD2B8, throw_helper from libgcc-eh.c, placed at 0x005bcf00 by
 * tools/libmatch.py. Third-party code, see THIRD_PARTY.md for its license and origin.
 * licence: gcc-runtime (GPL with the GCC runtime exception, see THIRD_PARTY.md) */
#define L_eh
#define runtime__forwardToAbort runtime__forwardToAbort
#define func_005BEE38 func_005BEE38
#define func_005BED78 func_005BED78
#define func_005BCA88 func_005BCA88
#define func_005BCB68 func_005BCB68
#define func_005BCEA8 func_005BCEA8
#define func_005BC638 func_005BC638
#define func_005BF910 func_005BF910
#define func_005BCBF8 func_005BCBF8
#define func_005BC6C0 func_005BC6C0
#define func_005BC6E8 func_005BC6E8
#define runtime__readS16At0x4_005BCEF8 runtime__readS16At0x4_005BCEF8
#define runtime__readS16At0x6_005BCEF0 runtime__readS16At0x6_005BCEF0
#define func_005BECB0 func_005BECB0
#define func_005BEC48 func_005BEC48
#define func_005BECE0 func_005BECE0
#define func_005BED48 func_005BED48
#define func_005BD7A0 func_005BD7A0
#define func_005BCD80 func_005BCD80
#define func_005BCC20 func_005BCC20
#define func_005BC5F0 func_005BC5F0
#define D_0065996C D_0065996C
#define func_005BD650 func_005BD650
#define func_005BC608 func_005BC608
#define func_005BD2B8 func_005BD2B8
#define add_fdes add_fdes
#define copy_reg copy_reg
#define count_fdes count_fdes
#define decode_sleb128 decode_sleb128
#define decode_stack_op decode_stack_op
#define decode_uleb128 decode_uleb128
#define dwarf_reg_size_table dwarf_reg_size_table
#define dwarf_reg_size_table_initialized dwarf_reg_size_table_initialized
#define eh_context_static eh_context_static
#define end_fde_sort end_fde_sort
#define execute_cfa_insn execute_cfa_insn
#define extract_cie_info extract_cie_info
#define fde_merge fde_merge
#define find_exception_handler find_exception_handler
#define find_fde find_fde
#define frame_init frame_init
#define func_005ADCC0 func_005ADCC0
#define func_005ADCE0 func_005ADCE0
#define get_eh_context get_eh_context
#define get_reg_addr get_reg_addr
#define init_reg_size_table init_reg_size_table
#define next_stack_level next_stack_level
#define object_mutex object_mutex
#define objects objects
#define old_find_exception_handler old_find_exception_handler
#define search_fdes search_fdes
#define strlen D_0057F260
#define throw_helper throw_helper
# 1 "libgcc2.c"

/* Copyright (C) 1989, 92, 93, 94, 95, 96, 97, 98, 1999, 2000
   Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file into combinations with other programs,
and to distribute those combinations without any restriction coming
from the use of this file.  (The General Public License restrictions
do apply in other respects; for example, they cover modification of
the file, and distribution when not linked into a combine
executable.)

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 32 "libgcc2.c"

# 1 "tconfig.h" 1

# 1 "gansidecl.h" 1
/* ANSI and traditional C compatibility macros.
   Copyright (C) 1996, 1997, 1998, 1999 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 21 "gansidecl.h"

# 1 "ansidecl.h" 1
/* ANSI and traditional C compatability macros
   Copyright 1991, 1992, 1996, 1999 Free Software Foundation, Inc.
   This file is part of the GNU C Library.

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  */
# 19 "ansidecl.h"

# 87 "ansidecl.h"

# 152 "ansidecl.h"

# 174 "ansidecl.h"

# 29 "gansidecl.h" 2

# 4 "tconfig.h" 2

# 37 "libgcc2.c" 2
# 1 "tsystem.h" 1
/* Get common system includes and various definitions and declarations
   based on target macros.
   Copyright (C) 2000 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 22 "tsystem.h"

# 1 "stddef.h" 1

typedef unsigned int size_t;
typedef int ptrdiff_t;

# 27 "tsystem.h" 2


extern void free (void *);


# 60 "tsystem.h"

# 75 "tsystem.h"

# 38 "libgcc2.c" 2

# 1 "machmode.h" 1
/* Machine mode definitions for GNU C-Compiler; included by rtl.h and tree.h.
   Copyright (C) 1991, 1993, 1994, 1996, 1998, 1999, 2000
   Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 22 "machmode.h"

enum machine_mode {
# 1 "machmode.def" 1
/* This file contains the definitions and documentation for the
   machine modes used in the GNU compiler.
   Copyright (C) 1987, 1992, 1994, 1997, 1998 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 23 "machmode.def"

# 34 "machmode.def"

# 65 "machmode.def"

VOIDmode,

BImode,
QImode,
HImode,
SImode,
DImode,
TImode,
OImode,

PQImode,
PHImode,
PSImode,
PDImode,

QFmode,
HFmode,
TQFmode,
SFmode,
DFmode,
XFmode,
TFmode,

QCmode,
HCmode,
SCmode,
DCmode,
XCmode,
TCmode,

CQImode,
CHImode,
CSImode,
CDImode,
CTImode,
COImode,

V2QImode,
V2HImode,
V2SImode,
V2DImode,

V4QImode,
V4HImode,
V4SImode,
V4DImode,

V8QImode,
V8HImode,
V8SImode,
V8DImode,

V2SFmode,
V2DFmode,

V4SFmode,
V4DFmode,

V8SFmode,
V8DFmode,

BLKmode,

CCmode,

# 31 "machmode.h" 2
MAX_MACHINE_MODE };


enum mode_class { MODE_RANDOM, MODE_INT, MODE_FLOAT, MODE_PARTIAL_INT, MODE_CC,
                  MODE_COMPLEX_INT, MODE_COMPLEX_FLOAT,
                  MODE_VECTOR_INT, MODE_VECTOR_FLOAT,
                  MAX_MODE_CLASS};

extern const enum mode_class mode_class[];




# 108 "machmode.h"


extern enum machine_mode mode_for_size (unsigned int,
                                                enum mode_class, int);

extern enum machine_mode smallest_mode_for_size
                                (unsigned int, enum mode_class);


extern enum machine_mode get_best_mode (int, int, unsigned int,
                                                enum machine_mode, int);




# 40 "libgcc2.c" 2
# 1 "defaults.h" 1
/* Definitions of various defaults for how to do assembler output
   (most of which are designed to be appropriate for GAS or for
   some BSD assembler).
   Copyright (C) 1992, 1996, 1997, 1998, 1999, 2000
   Free Software Foundation, Inc.
   Contributed by Ron Guilmette (rfg@monkeys.com)

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 25 "defaults.h"

# 44 "defaults.h"

# 105 "defaults.h"

# 127 "defaults.h"

# 41 "libgcc2.c" 2

# 1 "libgcc2.h" 1

/* Copyright (C) 2000
   Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 22 "libgcc2.h"

extern void func_005BC5F0 (void) __attribute__ ((__noreturn__));
extern void runtime__forwardToAbort (void) __attribute__ ((__noreturn__));
extern void *func_005BC608 (void *, void *, void *);
extern void func_005BC638 (void);
extern void *func_005BC6C0 (void);
extern void **func_005BC6E8 (void);
extern void ***func_005BCBF8 (void);
extern int func_005BCEA8 (void *);
extern void func_005BD2B8 (void);
extern void func_005BD7A0 (void *);
extern void func_005BD650 (void);
extern void func_005BCC20 (void) __attribute__ ((__noreturn__));
extern void func_005BCD80 (void) __attribute__ ((__noreturn__));
extern void __eprintf (const char *, const char *, unsigned int, const char *)
  __attribute__ ((__noreturn__));
extern void *func_005BCA88 (size_t);
extern void func_005BCB68 (void *);

struct bb;

struct exception_descriptor;
extern short int runtime__readS16At0x4_005BCEF8 (struct exception_descriptor *);
extern short int runtime__readS16At0x6_005BCEF0 (struct exception_descriptor *);

# 85 "libgcc2.h"
typedef int QItype __attribute__ ((mode (QI)));
typedef unsigned int UQItype __attribute__ ((mode (QI)));
typedef int HItype __attribute__ ((mode (HI)));
typedef unsigned int UHItype __attribute__ ((mode (HI)));

typedef int SItype __attribute__ ((mode (SI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));

typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));

typedef int TItype __attribute__ ((mode (TI)));
typedef unsigned int UTItype __attribute__ ((mode (TI)));

typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));

# 138 "libgcc2.h"

typedef int word_type __attribute__ ((mode (__word__)));

# 176 "libgcc2.h"
# 186 "libgcc2.h"
# 196 "libgcc2.h"








  struct DWstruct {DItype low, high;};

typedef union
{
  struct DWstruct s;
  TItype ll;
} DWunion;

# 48 "libgcc2.c" 2

# 66 "libgcc2.c"

# 99 "libgcc2.c"

# 130 "libgcc2.c"

# 162 "libgcc2.c"

# 182 "libgcc2.c"

# 200 "libgcc2.c"

# 300 "libgcc2.c"
# 310 "libgcc2.c"

# 331 "libgcc2.c"

# 353 "libgcc2.c"
# 386 "libgcc2.c"
# 460 "libgcc2.c"
# 551 "libgcc2.c"

# 577 "libgcc2.c"

# 602 "libgcc2.c"

# 614 "libgcc2.c"

# 642 "libgcc2.c"

# 662 "libgcc2.c"

# 694 "libgcc2.c"

# 704 "libgcc2.c"

# 736 "libgcc2.c"

# 746 "libgcc2.c"

# 778 "libgcc2.c"

# 788 "libgcc2.c"

# 824 "libgcc2.c"

# 834 "libgcc2.c"

# 853 "libgcc2.c"

# 872 "libgcc2.c"

# 891 "libgcc2.c"

# 908 "libgcc2.c"

# 959 "libgcc2.c"

# 981 "libgcc2.c"

# 1003 "libgcc2.c"

# 1025 "libgcc2.c"

# 1069 "libgcc2.c"

# 1143 "libgcc2.c"

# 1210 "libgcc2.c"
# 1248 "libgcc2.c"

# 1266 "libgcc2.c"

# 1286 "libgcc2.c"
# 1294 "libgcc2.c"

# 1314 "libgcc2.c"

# 1337 "libgcc2.c"

# 1353 "libgcc2.c"

# 1426 "libgcc2.c"
# 1439 "libgcc2.c"
# 1681 "libgcc2.c"

# 1752 "libgcc2.c"
# 1830 "libgcc2.c"
# 1849 "libgcc2.c"

# 2104 "libgcc2.c"

# 2398 "libgcc2.c"

# 2413 "libgcc2.c"

# 2424 "libgcc2.c"

# 2435 "libgcc2.c"
# 2462 "libgcc2.c"
# 2486 "libgcc2.c"

# 2513 "libgcc2.c"
# 2522 "libgcc2.c"

# 2574 "libgcc2.c"

# 2607 "libgcc2.c"

# 2642 "libgcc2.c"

# 2674 "libgcc2.c"

# 2686 "libgcc2.c"
# 2697 "libgcc2.c"
# 2705 "libgcc2.c"
# 2716 "libgcc2.c"

# 2745 "libgcc2.c"

# 2770 "libgcc2.c"

# 2825 "libgcc2.c"

# 2866 "libgcc2.c"

# 2888 "libgcc2.c"

# 2953 "libgcc2.c"

# 2970 "libgcc2.c"

# 1 "gthr.h" 1

typedef int __gthread_mutex_t;

extern int func_005ADCE0(int);
extern int func_005ADCC0(int);
static __inline__  int __gthread_mutex_lock(__gthread_mutex_t *mutex)

{ return func_005ADCE0(*mutex); }
static __inline__  int __gthread_mutex_unlock(__gthread_mutex_t *mutex)

{ return func_005ADCC0(*mutex); }
# 2978 "libgcc2.c" 2

void
runtime__forwardToAbort (void);

extern void (*D_0065996C)(void) __attribute__ ((__noreturn__));

void
func_005BC5F0 (void);

void *
func_005BC608 (void *catch_type, void *throw_type, void *obj);

void
func_005BC638 (void);

# 1 "eh-common.h" 1
/* EH stuff
   Copyright (C) 1997, 1998, 1999, 2000 Free Software Foundation, Inc.

This file is part of GNU CC.

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  */
# 21 "eh-common.h"

# 36 "eh-common.h"

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;

  void *info;

  void *table_index;

  char alloc_buffer[192]
      __attribute__((__aligned__(16)));
  unsigned alloc_mask;
};

typedef struct old_exception_table
{
  void *start_region;
  void *end_region;
  void *exception_handler;
} old_exception_table;

typedef struct exception_table
{
  void *start_region;
  void *end_region;
  void *exception_handler;
  void *match_info;
} exception_table;

typedef struct exception_lang_info
{
  short language;
  short version;
} exception_lang_info;

typedef struct exception_descriptor
{
  void *runtime_id_field;
  exception_lang_info lang;
  exception_table table[1];
} exception_descriptor;

struct __eh_info;

typedef void * (*__eh_matcher) (struct __eh_info *, void *,
                                         struct exception_descriptor *);

typedef struct __eh_info
{
  __eh_matcher match_function;
  short language;
  short version;
} __eh_info;

enum exception_source_language
  {
    EH_LANG_C89 = 0x0001,
    EH_LANG_C = 0x0002,
    EH_LANG_Ada83 = 0x0003,
    EH_LANG_C_plus_plus = 0x0004,
    EH_LANG_Cobol74 = 0x0005,
    EH_LANG_Cobol85 = 0x0006,
    EH_LANG_Fortran77 = 0x0007,
    EH_LANG_Fortran90 = 0x0008,
    EH_LANG_Pascal83 = 0x0009,
    EH_LANG_Modula2 = 0x000a,
    EH_LANG_Java = 0x000b,
    EH_LANG_Mips_Assembler = 0x8001
  };

# 3017 "libgcc2.c" 2

# 3059 "libgcc2.c"

static struct eh_context *eh_context_initialize (void);
static struct eh_context *eh_context_static (void);

extern struct eh_context * (*get_eh_context) (void);

void *
func_005BC6C0 (void);

void **
func_005BC6E8 (void);

extern int dwarf_reg_size_table_initialized;
extern char dwarf_reg_size_table[122];

static void
init_reg_size_table (void);

# 3112 "libgcc2.c"

static struct eh_context *
eh_context_initialize (void);

static struct eh_context *
eh_context_static (void);

# 3191 "libgcc2.c"

void *
func_005BCA88 (size_t size);

void
func_005BCB68 (void *p);

void ***
func_005BCBF8 (void);

void
func_005BCC20 (void);

void
func_005BCD80 (void);

int
func_005BCEA8 (void *rtime);

short
runtime__readS16At0x6_005BCEF0 (exception_descriptor *table);

short
runtime__readS16At0x4_005BCEF8 (exception_descriptor *table);

static void *
old_find_exception_handler (void *pc, old_exception_table *table)

{
  if (table)
    {
      int pos;
      int best = -1;

      for (pos = 0; table[pos].start_region != (void *) -1; ++pos)
        {
          if (table[pos].start_region <= pc && table[pos].end_region > pc)
            {

              if (best == -1 || (table[pos].end_region <= table[best].end_region
                        && table[pos].start_region >= table[best].start_region))
                best = pos;
            }

          else if (best >= 0 && table[pos].start_region > pc)
            break;
        }
      if (best != -1)
        return table[best].exception_handler;
    }

  return (void *) 0;
}

# 3515 "libgcc2.c"
static void *
find_exception_handler (void *pc, exception_descriptor *table,
                        __eh_info *eh_info, int rethrow, int *cleanup)

{

  void *retval = 0;
  *cleanup = 1;
  if (table)
    {
      int pos = 0;

      exception_table *tab = &(table->table[0]);

      if (rethrow)
        {

          pos = ((exception_table *) pc) - tab;
          pc = ((exception_table *) pc)->end_region - 1;

          if (tab[pos].start_region != (void *) -1)
            pos++;
        }
      else
        pc--;

      for ( ; tab[pos].start_region != (void *) -1; pos++)
        {
          if (tab[pos].start_region <= pc && tab[pos].end_region > pc)
            {
              if (tab[pos].match_info)
                {
                  __eh_matcher matcher = eh_info->match_function;

                  if (matcher)
                    {
                      void *ret = (*matcher)((void *) eh_info,
                                             tab[pos].match_info, table);
                      if (ret)
                        {
                          if (retval == 0)
                            retval = tab[pos].exception_handler;
                          *cleanup = 0;
                          break;
                        }
                    }
                }
              else
                {
                  if (retval == 0)
                    retval = tab[pos].exception_handler;
                }
            }
        }
    }
  return retval;
}

# 1 "frame.h" 1

/* Copyright (C) 1997, 1998, 1999, 2000 Free Software Foundation, Inc.
   Contributed by Jason Merrill <jason@cygnus.com>.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
# 24 "frame.h"

typedef struct frame_state
{
  void *cfa;
  void *eh_ptr;
  long cfa_offset;
  long base_offset;
  long args_size;
  long reg_or_offset[122+1];
  unsigned short cfa_reg;
  unsigned short retaddr_column;
  char saved[122+1];
  char indirect;
} frame_state;

struct object {

  void *pc_begin;
  void *pc_end;
  struct dwarf_fde *fde_begin;

  struct dwarf_fde **fde_array;
  size_t count;
  struct object *next;
};

extern void func_005BECB0 (void * );
extern void func_005BED48 (void *);
extern void func_005BEE38 (void *);

extern void func_005BEC48 (void *, struct object *);

extern void func_005BECE0 (void *, struct object *);

extern void *func_005BED78 (void *);

extern struct frame_state *func_005BF910 (void *, struct frame_state *);

# 284 "frame.h"
# 3586 "libgcc2.c" 2

typedef int ptr_type __attribute__ ((mode (pointer)));

# 3613 "libgcc2.c"

static __inline__  int
in_reg_window (int reg __attribute__ ((__unused__)),
               frame_state *udata __attribute__ ((__unused__)))

{
  return 0;
}

static word_type *
get_reg_addr (unsigned reg, frame_state *udata, frame_state *sub_udata)

{
  while (udata->saved[reg] == 2)
    {
      reg = udata->reg_or_offset[reg];
      if (in_reg_window (reg, udata))
        {
          udata = sub_udata;
          sub_udata = 0;
        }
    }
  if (udata->saved[reg] == 1)
    return (word_type *)(udata->cfa + udata->reg_or_offset[reg]);
  else
    abort ();
}

static __inline__  void *
get_reg (unsigned reg, frame_state *udata, frame_state *sub_udata)

{
  return (void *)(ptr_type) *get_reg_addr (reg, udata, sub_udata);
}

static __inline__  void
put_reg (unsigned reg, void *val, frame_state *udata)

{
  *get_reg_addr (reg, udata, 0) = (word_type)(ptr_type) val;
}

static void
copy_reg (unsigned reg, frame_state *udata, frame_state *target_udata)

{
  word_type *preg = get_reg_addr (reg, udata, 0);
  word_type *ptreg = get_reg_addr (reg, target_udata, 0);

  memcpy (ptreg, preg, dwarf_reg_size_table [reg]);
}

static __inline__  void *
get_return_addr (frame_state *udata, frame_state *sub_udata)

{
  return __builtin_extract_return_addr
    (get_reg (udata->retaddr_column, udata, sub_udata));
}

static __inline__  void
put_return_addr (void *val, frame_state *udata)

{
  val = __builtin_frob_return_addr (val);
  put_reg (udata->retaddr_column, val, udata);
}

static void *
next_stack_level (void *pc, frame_state *udata, frame_state *caller_udata)

{
  caller_udata = func_005BF910 (pc, caller_udata);
  if (! caller_udata)
    return 0;

  if (udata->saved[caller_udata->cfa_reg])
    caller_udata->cfa = get_reg (caller_udata->cfa_reg, udata, 0);
  else
    caller_udata->cfa = udata->cfa;
  if (caller_udata->indirect)
    caller_udata->cfa = * (void **) ((unsigned char *)caller_udata->cfa
                                     + caller_udata->base_offset);
  caller_udata->cfa += caller_udata->cfa_offset;

  return caller_udata;
}

void
func_005BD2B8 (void)

{
}

# 3741 "libgcc2.c"
static void *
throw_helper (struct eh_context *eh, void *pc, frame_state *my_udata,
              long *offset_p)

{
  frame_state ustruct2, *udata = &ustruct2;
  frame_state ustruct;
  frame_state *sub_udata = &ustruct;
  void *saved_pc = pc;
  void *handler;
  void *handler_p = 0;
  void *pc_p = 0;
  frame_state saved_ustruct;
  int new_eh_model;
  int cleanup = 0;
  int only_cleanup = 0;
  int rethrow = 0;
  int saved_state = 0;
  long args_size;
  __eh_info *eh_info = (__eh_info *)eh->info;

  if (eh->table_index != (void *) 0)
    rethrow = 1;

  memcpy (udata, my_udata, sizeof (*udata));

  handler = (void *) 0;
  for (;;)
    {
      frame_state *p = udata;
      udata = next_stack_level (pc, udata, sub_udata);
      sub_udata = p;

      if (! udata)
        break;

      if (udata->eh_ptr == 0)
        new_eh_model = 0;
      else
        new_eh_model = (((exception_descriptor *)(udata->eh_ptr))->
                                          runtime_id_field == ((void *) -2));

      if (rethrow)
        {
          rethrow = 0;
          handler = find_exception_handler (eh->table_index, udata->eh_ptr,
                                          eh_info, 1, &cleanup);
          eh->table_index = (void *)0;
        }
      else
        if (new_eh_model)
          handler = find_exception_handler (pc, udata->eh_ptr, eh_info,
                                            0, &cleanup);
        else
          handler = old_find_exception_handler (pc, udata->eh_ptr);

      if (handler)
        {
          if (cleanup)
            {
              if (!saved_state)
                {
                  saved_ustruct = *udata;
                  handler_p = handler;
                  pc_p = pc;
                  saved_state = 1;
                  only_cleanup = 1;
                }
            }
          else
            {
              only_cleanup = 0;
              break;
            }
        }

      pc = get_return_addr (udata, sub_udata) - 1;
    }

  if (saved_state)
    {
      udata = &saved_ustruct;
      handler = handler_p;
      pc = pc_p;
      if (only_cleanup)
        func_005BD2B8 ();
    }

  if (! handler)
    func_005BC5F0();

  eh->handler_label = handler;

  args_size = udata->args_size;

  if (pc == saved_pc)

    udata = my_udata;
  else
    {
      int i;

      void *handler_pc = pc;

      pc = saved_pc;
      memcpy (udata, my_udata, sizeof (*udata));

      while (pc != handler_pc)
        {
          frame_state *p = udata;
          udata = next_stack_level (pc, udata, sub_udata);
          sub_udata = p;

          for (i = 0; i < 122; ++i)
            if (i != udata->retaddr_column && udata->saved[i])
              {

                if (in_reg_window (i, udata)
                    && udata->saved[udata->retaddr_column] == 2
                    && udata->reg_or_offset[udata->retaddr_column] == i)
                  continue;
                copy_reg (i, udata, my_udata);
              }

          pc = get_return_addr (udata, sub_udata) - 1;
        }

      if (udata->saved[udata->retaddr_column] == 2)
        {
          i = udata->reg_or_offset[udata->retaddr_column];
          if (in_reg_window (i, udata))
            copy_reg (i, udata, my_udata);
        }
    }

  *offset_p = udata->cfa - my_udata->cfa + args_size;

  return handler;
}

void
func_005BD650 (void);

void
func_005BD7A0 (void *index);

# 4178 "libgcc2.c"
