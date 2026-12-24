// Host bindings for native CP1 templates. Keep this VM separate from the
// compiler VM when building the optional cp1-compile-cm1 executable.
#define cm1_init cp1_meta_vm_init
#define cm1_run cp1_meta_vm_run
#include "../cm1/cm1.h"

static void *globals[UINT16_MAX + 1];
static uint32_t global_count;
enum builtin { OUTPUT, LINE, RENDER, DEFINE, IS_DEFINED, BUILTIN_COUNT };
static uint8_t bindings[BUILTIN_COUNT];
static const char *output_path;
static FILE *output;

struct definition {
   struct definition *next;
   uint32_t key_len, value_len;
   char data[];
};
static struct definition *definitions;

static struct definition *lookup(const char *key, uint32_t len) {
   for (struct definition *d = definitions; d; d = d->next) {
      if (d->key_len == len && !memcmp(d->data, key, len)) return d;
   }
   return NULL;
}

static void define(const char *key, uint32_t key_len, const char *value, uint32_t value_len) {
   struct definition *d = malloc(sizeof(*d) + key_len + value_len);
   if (!d) { perror("meta definition"); exit(EXIT_FAILURE); }
   d->key_len = key_len;
   d->value_len = value_len;
   memcpy(d->data, key, key_len);
   memcpy(d->data + key_len, value, value_len);
   d->next = definitions;
   definitions = d;
}

static void render(const char *text, uint32_t len) {
   for (uint32_t i = 0; i < len; i++) {
      if (text[i] == '$' && i + 1 < len && text[i + 1] == '{') {
         const char *key = text + i + 2;
         const char *end = memchr(key, '}', len - i - 2);
         struct definition *d = end ? lookup(key, end - key) : NULL;
         if (d) {
            fwrite(d->data + d->key_len, 1, d->value_len, output);
            i = end - text;
            continue;
         }
      }
      fputc(text[i], output);
   }
}

void cp1_meta_global(uint32_t index, uint32_t size) {
   globals[index] = calloc(1, size ? size : 1);
   if (!globals[index]) { perror("meta global"); exit(EXIT_FAILURE); }
   global_count = index + 1;
}

static void *cm1_gvar(uint16_t index) {
   return globals[index];
}

// CM1 assigns C function indices in declaration order. CP1 emits only the
// declarations used by this template, so bind them by the IDs seeded in CP1.
void cp1_meta_bind(uint16_t index, uint32_t builtin) {
   if (index >= sizeof(bindings) || builtin >= sizeof(bindings)) {
      fprintf(stderr, "Invalid meta binding\n");
      exit(EXIT_FAILURE);
   }
   bindings[index] = builtin;
}

static void cm1_run_c(uint16_t index) {
   uint8_t builtin = bindings[index];
   if (builtin == LINE) { // L
      fputc('\n', output);
   } else {
      uint32_t len = cm1_pop_u32();
      const char *text = cm1_pop_ptr();
      if (builtin == OUTPUT) { // O
         fwrite(text, 1, len, output);
      } else if (builtin == RENDER) { // R
         render(text, len);
      } else {
         uint32_t key_len = cm1_pop_u32();
         const char *key = cm1_pop_ptr();
         if (builtin == DEFINE) { // D
            define(key, key_len, text, len);
         } else { // D-is
            struct definition *d = lookup(key, key_len);
            cm1_push_u(d && d->value_len == len && !memcmp(d->data + key_len, text, len));
            return;
         }
      }
   }
   cm1_push_ptr(NULL); // CM1 also reserves a result slot for void calls.
}

#include "../cm1/cm1.c"

void cp1_meta_run(void *bytecode, uint16_t entry) {
   // Delay creating the output until CM1 has compiled the entire template.
   output = fopen(output_path, "wb");
   if (!output) { perror(output_path); exit(EXIT_FAILURE); }
   cm1_bytecode = bytecode;
   cm1_lvar_pos = cm1_stack_pos = 0;
   cm1_run(entry);
}

void cp1_cm1_compile(char *path);

int cp1_cm1(char *path, const char *result) {
   output_path = result;
   cp1_cm1_compile(path);
   while (definitions) {
      struct definition *d = definitions;
      definitions = d->next;
      free(d);
   }
   while (global_count) free(globals[--global_count]);
   int error = ferror(output);
   if (fclose(output) || error) { perror(result); return 1; }
   return 0;
}
