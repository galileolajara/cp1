#include "meta/alloc.h"
#ifdef CP1_NEW
#include "out/compile2.cp1.c"
#else
#include "compile.cp1.c"
#endif
#include "meta/nested.h"

int main(int argc, char** argv) {
   return _Tcp1_Fmain_2(argc, argv);
}
