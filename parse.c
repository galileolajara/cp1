#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

// The Lemon grammar and the CP1-generated parser share these symbols.
// CM1 also has a lexer scratch buffer named string_mem.
#define string_mem cp1_string_mem
#define crc32c cp1_parser_crc32c
#ifdef CP1_NEW
#include "out/parser2.h"
#include "hashtable2.c"
#else
#include "out/parser.h"
#include "hashtable.c"
#endif

struct _Tcp1_Ttoken_data_i32 {
   uint32_t row;
   uint32_t col;
   int32_t id;
   int32_t id2;
   int32_t id3;
};
struct _Tcp1_Ttoken_data_f32 {
   uint32_t row;
   uint32_t col;
   float f32;
};
struct _Tcp1_Ttoken_data_f64 {
   uint32_t row;
   uint32_t col;
   double f64;
};
struct _Tcp1_Ttoken_data_u64 {
   uint32_t row;
   uint32_t col;
   uint64_t u64;
};
struct _Tcp1_Ttoken_data_index {
   int v[15];
   int c;
};
union _Tcp1_Ttoken_data {
   struct _Tcp1_Ttoken_data_i32 basic;
   struct _Tcp1_Ttoken_data_f32 f32;
   struct _Tcp1_Ttoken_data_f64 f64;
   struct _Tcp1_Ttoken_data_u64 u64;
   struct _Tcp1_Ttoken_data_index index;
   void* pointer;
};

/*
void _Tcp1_Fpreprocess_init_0() {
#ifdef _WIN32
   _Tcp1_Fpreprocess_def_2("windows", 7);
#endif
#ifdef __APPLE__
   _Tcp1_Fpreprocess_def_2("apple", 5);
	#ifdef TARGET_OS_MAC
   _Tcp1_Fpreprocess_def_2("macos", 5);
	#endif
#endif
#ifdef __linux__
   _Tcp1_Fpreprocess_def_2("linux", 5);
#endif
#ifdef __unix__
   _Tcp1_Fpreprocess_def_2("unix", 4);
#endif
#ifdef BSD
   _Tcp1_Fpreprocess_def_2("bsd", 3);
#endif
#ifdef __FreeBSD__
   _Tcp1_Fpreprocess_def_2("freebsd", 7);
#endif
#ifdef __OpenBSD__
   _Tcp1_Fpreprocess_def_2("openbsd", 7);
#endif
#ifdef __TetBSD__
   _Tcp1_Fpreprocess_def_2("netbsd", 6);
#endif
#ifdef __DragonFly__
   _Tcp1_Fpreprocess_def_2("dragonfly", 9);
#endif
#if defined(_LP64) || defined(__LP64__)
   _Tcp1_Fpreprocess_def_2("cpu64", 5);
#endif
}
*/

extern int _Tcp1_Glast_token;
extern int _Tcp1_Glast_last_token;

typedef int _Tcp1_Texpr_i;
typedef int _Tcp1_Tid;
typedef int _Tcp1_Tinclude;
typedef int _Tcp1_Tat;
typedef int8_t _Tcp1_Tbasic_type_id;
typedef int8_t _Tcp1_Tunary;
typedef int8_t _Tcp1_Tmath;
typedef int8_t _Tcp1_Texpr_type;
typedef int8_t _Tcp1_Texpr_int;
typedef int8_t _Tcp1_Tname_type;
typedef int8_t _Tcp1_Tstmt_type;
typedef int8_t _Tcp1_Tcompare;
typedef int8_t _Tcp1_Tassign;
typedef int8_t _Tcp1_Tbools;
typedef int _Tcp1_Ttoken;
struct _Tcp1_Tstmt_space;
struct _Tcp1_Tstmt;
struct _Tcp1_Texpr_data;
#ifdef CP1_NEW
#include "out/export.h"
#else
#include "export.h"
#endif

extern int _Tcp1_Glast_row;
extern int _Tcp1_Glast_col;
extern int _Tcp1_Grow;
extern int _Tcp1_Gcol;
int _Tcp1_Glast_row;
int _Tcp1_Glast_col;
int _Tcp1_Grow;
int _Tcp1_Gcol;

extern char* input_path;

#ifdef CP1_NEW
#include "out/cp1_parse.c"
#else
#include "cp1_parse.c"
#endif

struct cp1_lexer {
   const char *start;
   const char *cursor;
};

void* _Tcp1_Tparser_Falloc_0() {
   return cp1ParseAlloc(malloc);
}

void _Tcp1_Tparser_Ffree_1(void* parser) {
   cp1ParseFree(parser, free);
}

int _Tcp1_Fchar_escape_value_1(char c) {
   switch(c) {
      case 'a': return '\a';
      case 'b': return '\b';
      case 'f': return '\f';
      case 'n': return '\n';
      case 'r': return '\r';
      case 't': return '\t';
      case 'v': return '\v';
      case '\\': return '\\';
      case '\'': return '\'';
      case '"': return '"';
      case '0': return '\0';
      default:
         printf("%s:%u:%u: Invalid escape sequence '\\%c'\n", input_path, _Tcp1_Grow, _Tcp1_Gcol, c);
         exit(EXIT_FAILURE);
   }
}

#ifdef CP1_NEW
#include "out/lex.c"
#else
#include "lex.c"
#endif

void cp1_clear_lexer(void) {
   free(string_mem);
   string_mem = NULL;
   meta_is_js = 0;
   meta_start = lex_part_1 = NULL;
   meta_col = 0;
   _Tcp1_Glast_row = _Tcp1_Glast_col = _Tcp1_Grow = _Tcp1_Gcol = 0;
   _Tcp1_Gstring_buf = _Tcp1_Gtemplate_name_buf = NULL;
   _Tcp1_Gstring_len = _Tcp1_Gtemplate_name_len = 0;
   _Tcp1_Gtemplate_code_indention = _Tcp1_Gtemplate_code_line_c = 0;
}
