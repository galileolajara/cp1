// A native template with globals, a macro, and four host bindings.
void _FO_2(const char *s, uint32_t len);
void _FD_4(char *key, uint8_t key_len, char *value, uint8_t value_len);
void _FR_2(char *s, uint32_t len);
void _FL_0();

#define MARK 42
int32_t counter;
int32_t table[4];
int32_t helper(int32_t x) { return x * 2; }

int main() {
   if (counter || table[2]) { _FO_2("dirty", 5); }
   counter = 1;
   table[2] = helper(21);
   if (table[2] == MARK) {
      _FD_4("k", 1, "first", 5);
      _FR_2("${k}", 4);
      _FL_0();
   }
   return 0;
}
