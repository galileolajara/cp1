// Link against the same parser and CM1 objects as cp1-compile. Run every
// input/output pair in this process, bypassing the compiler's cache lookup.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <sys/resource.h>
#endif
#include "crc32c.h"

int cp1_parse(const char *path, const char *cache_path);
int cp1_cm1(char *path, const char *result);

int main(int argc, char **argv) {
   if (argc < 3 || argc % 2 == 0) return 2;
   // Repeated opens should not need more file descriptors than one job.
#ifndef _WIN32
   struct rlimit limit;
   if (!getrlimit(RLIMIT_NOFILE, &limit) && limit.rlim_cur > 64) {
      limit.rlim_cur = 64;
      if (setrlimit(RLIMIT_NOFILE, &limit)) { perror("setrlimit"); return 2; }
   }
#endif
   int failed = 0;
   for (int i = 1; i < argc; i += 2) {
      char *input = argv[i], *output = argv[i + 1];
      const char *ext = strrchr(input, '.');
      int status;
      if (ext && !strcmp(ext, ".cp1")) {
         size_t len = strlen(output);
         if (!len) return 2;
         char suffix = output[len - 1];
         status = cp1_parse(input, output);
         if (output[len - 1] != suffix) {
            fprintf(stderr, "parser changed the requested cache suffix for %s\n", input);
            return 2;
         }
      } else if (ext && !strcmp(ext, ".c")) {
         status = cp1_cm1(input, output);
      } else {
         return 2;
      }
      if (status) {
         fprintf(stderr, "failed on input %d (%s)\n", (i + 1) / 2, input);
         // Also exercise recovery from errors that return to the caller.
         failed = 1;
      }
   }
   return failed;
}
