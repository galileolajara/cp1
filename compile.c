#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
void _Tcp1_Foutput_reserve_1(uint32_t);
extern char* output_data;
extern uint32_t output_len;
void _Tcp1_Fwrite_str_node_2(uint32_t len, char* buf) {
   // no need to call output-reserve because
   // it is called at write-str of Cp1/str.cp1
   // before calling this function
   output_data[output_len++] = '"';
   for (int i = 0; i < len; i ++) {
      switch(buf[i]) {
         case '\a': output_data[output_len++] = '\\'; output_data[output_len++] = 'a'; break;
         case '\b': output_data[output_len++] = '\\'; output_data[output_len++] = 'b'; break;
         case '\f': output_data[output_len++] = '\\'; output_data[output_len++] = 'f'; break;
         case '\n': output_data[output_len++] = '\\'; output_data[output_len++] = 'n'; break;
         case '\r': output_data[output_len++] = '\\'; output_data[output_len++] = 'r'; break;
         case '\t': output_data[output_len++] = '\\'; output_data[output_len++] = 't'; break;
         case '\v': output_data[output_len++] = '\\'; output_data[output_len++] = 'v'; break;
         case '\\': output_data[output_len++] = '\\'; output_data[output_len++] = '\\'; break;
         case '\'': output_data[output_len++] = '\''; break;
         case '"':  output_data[output_len++] = '\\'; output_data[output_len++] = '"'; break;
         case '\0': output_data[output_len++] = '\\'; output_data[output_len++] = '0'; break;
         default:   output_data[output_len++] = buf[i];
      }
   }
   output_data[output_len++] = '"';
}

void _Tcp1_Fwrite_char_1(char c) {
   _Tcp1_Foutput_reserve_1(4);
   output_data[output_len++] = '\'';
   switch(c) {
      case '\a': output_data[output_len++] = '\\'; output_data[output_len++] = 'a'; break;
      case '\b': output_data[output_len++] = '\\'; output_data[output_len++] = 'b'; break;
      case '\f': output_data[output_len++] = '\\'; output_data[output_len++] = 'f'; break;
      case '\n': output_data[output_len++] = '\\'; output_data[output_len++] = 'n'; break;
      case '\r': output_data[output_len++] = '\\'; output_data[output_len++] = 'r'; break;
      case '\t': output_data[output_len++] = '\\'; output_data[output_len++] = 't'; break;
      case '\v': output_data[output_len++] = '\\'; output_data[output_len++] = 'v'; break;
      case '\\': output_data[output_len++] = '\\'; output_data[output_len++] = '\\'; break;
      case '\'': output_data[output_len++] = '\\'; output_data[output_len++] = '\''; break;
      case '"':  output_data[output_len++] = '\\'; output_data[output_len++] = '"'; break;
      case '\0': output_data[output_len++] = '\\'; output_data[output_len++] = '0'; break;
      default:   output_data[output_len++] = c;
   }
   output_data[output_len++] = '\'';
}
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#ifndef _WIN32
#include <spawn.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/wait.h>
extern char **environ;
#endif
extern char _Tcp1_Ginclude_dir[];
extern uint16_t _Tcp1_Ginclude_dir_len;
extern char** _Tcp1_Ginclude_path_v;
extern uint16_t* _Tcp1_Ginclude_path_len_v;
extern uint8_t _Tcp1_Ginclude_path_c;
#define cp1_tmp_len 17 // number of characters in cp1-tmp/XXXXXXXX/
static struct compiler_files {
   char cp1_tmp[1024];
   char cp1_tmp_js[1024];
   char parser_path[4096 + 16];
   FILE *fdeps;
} files;
#include <sys/stat.h>
void hex32(char* out, uint32_t hex) {
   uint8_t i = 0;
   uint8_t n;
   n = hex >> 28;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 24) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 20) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 16) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 12) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 8) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = (hex >> 4) & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
   n = hex & 15;
   out[i++] = n < 10 ? '0' + n : 'a' + n - 10;
}
#include "build-crc32c.c"
void _Tcp1_Fc_init_1(uint32_t js_crc32c) {
   #ifdef _WIN32
   mkdir("cp1-tmp");
   #else
   mkdir("cp1-tmp", 0755);
   #endif

   memcpy(files.cp1_tmp, "cp1-tmp/", 8);
   hex32(&files.cp1_tmp[8], _Tcp1_Fbuild_crc32c_0());
   files.cp1_tmp[cp1_tmp_len - 1] = '\0';
   #ifdef _WIN32
   mkdir(files.cp1_tmp);
   #else
   mkdir(files.cp1_tmp, 0755);
   #endif
   files.cp1_tmp[cp1_tmp_len - 1] = '/';

   memcpy(files.cp1_tmp_js, "cp1-tmp/", 8);
   hex32(&files.cp1_tmp_js[8], js_crc32c);
   files.cp1_tmp_js[cp1_tmp_len - 1] = '\0';
   #ifdef _WIN32
   mkdir(files.cp1_tmp_js);
   #else
   mkdir(files.cp1_tmp_js, 0755);
   #endif
   files.cp1_tmp_js[cp1_tmp_len - 1] = '/';

   memcpy(files.parser_path, _Tcp1_Ginclude_dir, _Tcp1_Ginclude_dir_len);
   #ifdef CP1_NEW
   memcpy(files.parser_path + _Tcp1_Ginclude_dir_len, "/out/cp1-parse", 15);
   #else
   memcpy(files.parser_path + _Tcp1_Ginclude_dir_len, "/bin/cp1-parse", 15);
   #endif
}
bool _Tcp1_Fwrite_file_3(char* _Lpath_0, void* _Ldata_1, size_t _Lsize_2);
void _Tcp1_Fread_4(char* _Lin_path_cp1_0, uint16_t _Lin_path_cp1_len_1, bool strdup, bool require);
uint32_t _Tcp1_Fquickjs_hex_2(char* js_data, uint32_t code_crc32c) {
   int i = 0;
   js_data[i++] = '/';
   js_data[i++] = '/';
   js_data[i++] = ' ';
   hex32(&js_data[i], code_crc32c);
   i += 8;
   js_data[i++] = ' ';
   return i;
}
bool _Tcp1_Fmeta_begin_8(char* path, uint8_t path_len, char* tplt_name, uint8_t tplt_name_len, uint32_t code_crc32c, uint32_t arg_crc32c, bool require, bool js) {
   char *name = files.cp1_tmp_js;
   int start = path_len >= 8 && !memcmp(path, "cp1-tmp-", 8) ? 0 : cp1_tmp_len;
   int len = start + snprintf(name + start, sizeof(files.cp1_tmp_js) - start,
      "%.*s-%.*s-%08x.%s", path_len, path, tplt_name_len, tplt_name, arg_crc32c, js ? "js" : "cp1");
   // The parser protocol uses one byte for a path length.
   if (len + 4 > UINT8_MAX) {
      fprintf(stderr, "Meta output path exceeds 255 bytes: %s.cp1\n", name);
      exit(EXIT_FAILURE);
   }
   strcpy(name + len, ".cp1");
   FILE *cached = fopen(name, "rb");
   if (cached) {
      char actual[12], expected[12];
      _Tcp1_Fquickjs_hex_2(expected, code_crc32c);
      size_t size = fread(actual, 1, sizeof(actual), cached);
      fclose(cached);
      if (size == sizeof(actual) && !memcmp(expected, actual, size)) {
         _Tcp1_Fread_4(name, len + 4, true, require);
         return false;
      }
   }
   name[len] = '\0';
   return true;
}
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <libgen.h>  // For dirname()
#include <unistd.h>  // For access()
void create_folders_recursively(const char *file_path) {
    char path[1024];  
    strncpy(path, file_path, sizeof(path));
    path[sizeof(path) - 1] = '\0';

    // Get directory path from file path
    char *dir_path = dirname(path);

    // Tokenize path components
    char temp_path[1024] = {0};
    char *token = strtok(dir_path, "/");

    // Skip first directory
    int first = 1;
    while (token != NULL) {
        if (first) {
            first = 0;
            strcat(temp_path, token);
        } else {
            strcat(temp_path, "/");
            strcat(temp_path, token);

            // Check if directory exists
            // printf("trying to create directory %s\n", temp_path);
            if (access(temp_path, F_OK) != 0) {
                if (
                     #ifdef _WIN32
                     mkdir(temp_path) != 0
                     #else
                     mkdir(temp_path, 0755) != 0
                     #endif
                     && errno != EEXIST) {
                    perror("mkdir failed");
                    return;
                }
            }
        }
        token = strtok(NULL, "/");
    }
}
#include "system2.h"
int cp1_qjs(char *path, const char *source, size_t len);
int cp1_compile_meta(char *bin, char *path, char *c_path);
int cp1_cm1(char *path, const char *result);

static void publish(const char *tmp, const char *path) {
   #ifdef _WIN32
   unlink(path);
   #endif
   if (rename(tmp, path) != 0) {
      perror(path);
      unlink(tmp);
      exit(EXIT_FAILURE);
   }
}

static void save_template(const char *path, char *data, uint32_t len) {
   create_folders_recursively(path);
   char tmp[1050];
   snprintf(tmp, sizeof(tmp), "%s-%u", path, (unsigned)getpid());
   if (!_Tcp1_Fwrite_file_3(tmp, data, len)) {
      perror(tmp);
      unlink(tmp);
      exit(EXIT_FAILURE);
   }
   publish(tmp, path);
}

static void read_template_result(bool require) {
   strcat(files.cp1_tmp_js, ".cp1");
   _Tcp1_Fread_4(files.cp1_tmp_js, strlen(files.cp1_tmp_js), true, require);
}

void _Tcp1_Fjs_end_3(char *data, uint32_t len, bool require) {
   save_template(files.cp1_tmp_js, data, len);
   char cwd[4096];
   if (!getcwd(cwd, sizeof(cwd))) { perror("getcwd"); exit(EXIT_FAILURE); }
   if (cp1_qjs(files.cp1_tmp_js, data, len)) exit(EXIT_FAILURE);
   if (chdir(cwd) != 0) { perror(cwd); exit(EXIT_FAILURE); }
   read_template_result(require);
}

void _Tcp1_Fmeta_end_3(char *data, uint32_t len, bool require) {
   save_template(files.cp1_tmp_js, data, len);
   char c_path[1050], tmp[1050], result[1050];
   snprintf(c_path, sizeof(c_path), "%s-%u.c", files.cp1_tmp_js, (unsigned)getpid());
   snprintf(tmp, sizeof(tmp), "%s.cp1-%u", files.cp1_tmp_js, (unsigned)getpid());
   snprintf(result, sizeof(result), "%s.cp1", files.cp1_tmp_js);

   // The parser has the same installation root as the compiler. Use its
   // absolute path for argv[0] so the inner invocation needs no PATH lookup.
   struct compiler_files parent = files;
   memset(&files, 0, sizeof(files));
   int status = cp1_compile_meta(parent.parser_path, parent.cp1_tmp_js, c_path);
   files = parent;
   if (!status) status = cp1_cm1(c_path, tmp);
   unlink(c_path);
   if (status) {
      unlink(tmp);
      exit(EXIT_FAILURE);
   }
   publish(tmp, result);
   read_template_result(require);
}
void _Tcp1_Fdeps_init_1(const char* path) {
   files.fdeps = fopen(path, "w");
   if (files.fdeps == NULL) {
      printf("Cannot open file for writing: %s\n", path);
      exit(EXIT_FAILURE);
   }
}
void _Tcp1_Fdeps_output_1(const char* path) {
   if (files.fdeps != NULL) {
      fprintf(files.fdeps, "%s:", path);
   }
}
void _Tcp1_Fdeps_close_0() {
   if (files.fdeps != NULL) {
      fprintf(files.fdeps, "\n");
      fclose(files.fdeps);
   }
}
char* _Tcp1_Freq_parse_3(const char* path, uint8_t path_len, bool require) {
   // const char* path = *ppath;
   const char* fullpath;
   char cp1_tmp2[1024];
   char* tmp = files.cp1_tmp;
   struct stat s;
   if (files.cp1_tmp == path /* memcmp(path, files.cp1_tmp, cp1_tmp_len) == 0 */) {
      stat_tmp:
      if (stat(path, &s) == 0) {
         memcpy(cp1_tmp2, path, path_len + 1);
         fullpath = cp1_tmp2;
      } else {
         goto notfound;
      }
      // memcpy(tmp, path, path_len + 1);
      tmp[path_len] = '-';
      tmp[path_len + 1] = require ? 'b' : 'h';
      tmp[path_len + 2] = '\0';
   } else if (files.cp1_tmp_js == path /* memcmp(path, files.cp1_tmp_js, cp1_tmp_len) == 0 */) {
      tmp = files.cp1_tmp_js;
      goto stat_tmp;
   } else {
      if (stat(path, &s) == 0) {
         // printf("file '%s' was found\n", path);
         fullpath = path;
         if (files.fdeps != NULL) {
            fprintf(files.fdeps, " %s", fullpath);
         }
      } else {
         for (uint8_t i = 0; i < _Tcp1_Ginclude_path_c; i++) {
            memcpy(_Tcp1_Ginclude_path_v[i] + _Tcp1_Ginclude_path_len_v[i], path, path_len);
            _Tcp1_Ginclude_path_v[i][_Tcp1_Ginclude_path_len_v[i] + path_len] = 0;
            // printf("trying file '%.*s'\n", _Tcp1_Ginclude_path_len_v[i] + path_len, _Tcp1_Ginclude_path_v[i]);
            if (stat(_Tcp1_Ginclude_path_v[i], &s) == 0) {
               // printf("file '%s' was found\n", _Tcp1_Ginclude_path_v[i]);
               fullpath = _Tcp1_Ginclude_path_v[i];
               if (files.fdeps != NULL) {
                  fprintf(files.fdeps, " %s", fullpath);
               }
               goto found;
            }
         }
         memcpy(&_Tcp1_Ginclude_dir[_Tcp1_Ginclude_dir_len], "/include/", 9);
         memcpy(&_Tcp1_Ginclude_dir[_Tcp1_Ginclude_dir_len + 9], path, path_len);
         _Tcp1_Ginclude_dir[_Tcp1_Ginclude_dir_len + 9 + path_len] = 0;
         // printf("trying file '%s'\n", _Tcp1_Ginclude_dir);
         if (stat(_Tcp1_Ginclude_dir, &s) == 0) {
            // printf("file '%s' was found\n", _Tcp1_Ginclude_path_v[i]);
            fullpath = _Tcp1_Ginclude_dir;
            if (files.fdeps != NULL) {
               fprintf(files.fdeps, " %s", fullpath);
            }
         } else {
            notfound:
            printf("Cannot find file '%s'\n", path);
            exit(EXIT_FAILURE);
         }
      }
      found:;
      memcpy(tmp + cp1_tmp_len, path, path_len);
      tmp[cp1_tmp_len + path_len] = '-';
      tmp[cp1_tmp_len + path_len + 1] = require ? 'b' : 'h';
      tmp[cp1_tmp_len + path_len + 2] = '\0';
   }
   struct stat s2;
   if (stat(tmp, &s2) == 0) {
      // printf("comparing timestamps of %s and %s\n", tmp, path);
#ifdef _WIN32
      if (s2.st_mtime > s.st_mtime) {
         return tmp;
      }
#else
#ifdef __APPLE__
      if (s2.st_mtimespec.tv_sec > s.st_mtimespec.tv_sec) {
         // printf("cached\n");
         return tmp;
      } else if ((s2.st_mtimespec.tv_sec == s.st_mtimespec.tv_sec) && (s2.st_mtimespec.tv_nsec > s.st_mtimespec.tv_nsec)) {
         // printf("cached\n");
         return tmp;
      }
#else
      if (s2.st_mtim.tv_sec > s.st_mtim.tv_sec) {
         // printf("cached\n");
         return tmp;
      } else if ((s2.st_mtim.tv_sec == s.st_mtim.tv_sec) && (s2.st_mtim.tv_nsec > s.st_mtim.tv_nsec)) {
         // printf("cached\n");
         return tmp;
      }
#endif
#endif
   }
   create_folders_recursively(tmp);
   #ifdef _WIN32
   char command[sizeof(files.parser_path) + 4096 + sizeof(files.cp1_tmp) + 16];
   snprintf(command, sizeof(command), "\"%s\" \"%s\" \"%s\"", files.parser_path, fullpath, tmp);
   // printf("command: %s\n", command);
   if (system2(command) != 0) {
      exit(EXIT_FAILURE);
   }
   #else
   char *argv[] = {"cp1-parse", (char *)fullpath, tmp, NULL};
   pid_t pid;
   int error = posix_spawn(&pid, files.parser_path, NULL, NULL, argv, environ);
   if (error) {
      fprintf(stderr, "%s: %s\n", files.parser_path, strerror(error));
      exit(EXIT_FAILURE);
   }
   int status;
   while (waitpid(pid, &status, 0) == -1) {
      if (errno == EINTR) continue;
      perror("cp1-parse");
      exit(EXIT_FAILURE);
   }
   if (status != 0) exit(EXIT_FAILURE);
   #endif
   return tmp;
}
