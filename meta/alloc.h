// Track allocations for a single parse or nested compilation, including
// old quick-alloc blocks. Each translation unit has its own active list.
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

struct cp1_block {
   struct cp1_block *next;
   size_t size;
};
static struct cp1_block **cp1_blocks;

static void *cp1_malloc(size_t size) {
   if (!cp1_blocks) return malloc(size);
   if (size > SIZE_MAX - sizeof(struct cp1_block)) {
      fprintf(stderr, "CP1 allocation is too large\n");
      exit(EXIT_FAILURE);
   }
   struct cp1_block *b = malloc(sizeof(*b) + size);
   if (!b) { perror("CP1"); exit(EXIT_FAILURE); }
   b->next = *cp1_blocks;
   b->size = size;
   *cp1_blocks = b;
   return b + 1;
}

static void *cp1_realloc(void *ptr, size_t size) {
   if (!cp1_blocks) return realloc(ptr, size);
   void *data = cp1_malloc(size);
   if (ptr) {
      size_t old = ((struct cp1_block *)ptr)[-1].size;
      memcpy(data, ptr, old < size ? old : size);
   }
   return data;
}

static void cp1_free(void *ptr) {
   if (!cp1_blocks) free(ptr);
}

static void cp1_release_blocks(struct cp1_block *blocks) {
   while (blocks) {
      struct cp1_block *next = blocks->next;
      free(blocks);
      blocks = next;
   }
}

#define malloc cp1_malloc
#define realloc cp1_realloc
#define free cp1_free
