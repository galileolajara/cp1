#undef malloc
#undef realloc
#undef free

// The outer compiler is suspended while the generated .cp1 is compiled.
// Save its globals, including arena and hashtable pointers, without copying
// the objects they refer to. Nested calls start with zero-initialized state.
static const struct {
   void *address;
   size_t size;
} cp1_globals[] = {
#define CP1_GLOBAL(name) { &name, sizeof(name) },
#ifdef CP1_NEW
#include "out/globals2.h"
#else
#include "out/globals.h"
#endif
#undef CP1_GLOBAL
};

int cp1_compile_meta(char *path, char *c_path) {
   // Preserve the outer installation root for the inner include search.
   char bin[sizeof(_Tcp1_Ginclude_dir) + sizeof("/bin/cp1-compile")];
   memcpy(bin, _Tcp1_Ginclude_dir, _Tcp1_Ginclude_dir_len);
   strcpy(bin + _Tcp1_Ginclude_dir_len, "/bin/cp1-compile");
   size_t total = 0;
   for (size_t i = 0; i < sizeof(cp1_globals)/sizeof(*cp1_globals); i++)
      total += cp1_globals[i].size;
   char *saved = malloc(total);
   if (!saved) { perror("meta compiler state"); return 1; }
   char *p = saved;
   for (size_t i = 0; i < sizeof(cp1_globals)/sizeof(*cp1_globals); i++) {
      memcpy(p, cp1_globals[i].address, cp1_globals[i].size);
      memset(cp1_globals[i].address, 0, cp1_globals[i].size);
      p += cp1_globals[i].size;
   }

   struct cp1_block **parent = cp1_blocks, *blocks = NULL;
   cp1_blocks = &blocks;
   _Tcp1_Gemit_cm1 = true;
   char *args[] = {bin, "-c", c_path, path, NULL};
   int status = _Tcp1_Fmain_2(4, args);
   cp1_blocks = parent;
   cp1_release_blocks(blocks);
   p = saved;
   for (size_t i = 0; i < sizeof(cp1_globals)/sizeof(*cp1_globals); i++) {
      memcpy(cp1_globals[i].address, p, cp1_globals[i].size);
      p += cp1_globals[i].size;
   }
   free(saved);
   return status;
}
