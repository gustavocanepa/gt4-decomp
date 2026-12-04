/* compiler: ee-gcc2.96-stl */
/* func_00606020: SGI STL __default_alloc_template<false, 0>::_S_chunk_alloc, instantiated from
   include/stl/stl_alloc.h (not spelled out: the template's own static members give the
   retail register homes). The game's malloc is func_00575DC8; __THROW_BAD_ALLOC only shapes
   _S_oom_malloc (func_00605F40), which is not instantiated here. The mangled names of
   _S_oom_malloc and of the static members (_S_start_free 0x617A88, _S_end_free 0x617A80,
   _S_heap_size 0x617A84) get their addresses from tools/resolve_symbols.py. */
#include <stl_config.h>
extern "C" void *func_00575DC8(unsigned int);
extern "C" void func_005A3140(int) __attribute__((noreturn));
#define malloc func_00575DC8
#define __THROW_BAD_ALLOC func_005A3140(1)
#include <stl_alloc.h>
template char *__default_alloc_template<false, 0>::_S_chunk_alloc(size_t, int &);
