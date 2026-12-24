// Reuse the function name with another signature and change the binding
// order. Neither the preprocessor nor D-is should see seed.c's definitions.
bool _FD_is_4(char *k, uint8_t klen, char *v, uint8_t vlen);
void _FO_2(const char *s, uint32_t len);
int32_t helper() { return 7; }
int main() {
#ifdef MARK
   _FO_2("preprocessor", 12);
#endif
   if (_FD_is_4("k", 1, "first", 5)) { _FO_2("dirty", 5); }
   if (helper() == 7) { _FO_2("second", 6); }
   return 0;
}
