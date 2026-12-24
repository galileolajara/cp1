#include "meta/alloc.h"
#ifdef CP1_NEW
#include "out/parser2.h"
#include "out/parse2.cp1.c"
#else
#include "out/parser.h"
#include "parse.cp1.c"
#endif
#undef malloc
#undef realloc
#undef free

void cp1_clear_lexer(void);

// Each file gets a fresh parser arena, even when compiling a meta template.
// The compiler only consumes the two cache files after this call returns.
int cp1_parse(const char *path, const char *cache_path) {
   struct cp1_block *blocks = NULL;
   cp1_blocks = &blocks;
   int status = cp1_parse_file((char *)path, (char *)cache_path);
   cp1_blocks = NULL;
   cp1_clear_lexer();
#define CLEAR(name) memset(&name, 0, sizeof(name));
   CP1_PARSER_GLOBALS(CLEAR)
#undef CLEAR
   cp1_release_blocks(blocks);
   return status;
}
