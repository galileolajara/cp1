/*
 * QuickJS interpreter for CP1 templates
 * 
 * Copyright (c) 2017-2021 Fabrice Bellard
 * Copyright (c) 2017-2021 Charlie Gordon
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <string.h>
#include "quickjs-libc.h"

#ifdef __TINYC__
void *alloca(size_t size) {
   return malloc(size);
}
#endif

static JSContext *new_context(JSRuntime *rt) {
   JSContext *ctx = JS_NewContext(rt);
   if (ctx) {
      js_init_module_std(ctx, "std");
      js_init_module_os(ctx, "os");
   }
   return ctx;
}

static int eval(JSContext *ctx, const char *source, size_t len,
                const char *path, int module) {
   int flags = module ? JS_EVAL_TYPE_MODULE : JS_EVAL_TYPE_GLOBAL;
   JSValue value = JS_Eval(ctx, source, len, path, flags | JS_EVAL_FLAG_COMPILE_ONLY);
   // JS_DetectModule only inspects the first token. CP1 puts declarations
   // before template imports, so retry a failed parse before running any code.
   if (!module && JS_IsException(value) &&
       (strstr(source, "import") || strstr(source, "export"))) {
      JS_FreeValue(ctx, JS_GetException(ctx));
      return eval(ctx, source, len, path, 1);
   }
   if (!JS_IsException(value)) {
      if (module && js_module_set_import_meta(ctx, value, 1, 1) < 0) {
         JS_FreeValue(ctx, value);
         value = JS_EXCEPTION;
      } else {
         value = JS_EvalFunction(ctx, value);
         if (module && !JS_IsException(value)) value = js_std_await(ctx, value);
      }
   }
   int failed = JS_IsException(value);
   if (failed) js_std_dump_error(ctx);
   JS_FreeValue(ctx, value);
   return failed;
}

int cp1_qjs(char *path, const char *source, size_t len) {
   // Each expansion gets fresh globals, modules, jobs and event handlers.
   static const char init[] =
      "import * as std from 'std';\n"
      "import * as os from 'os';\n"
      "globalThis.std = std; globalThis.os = os;\n";
   JSRuntime *rt = JS_NewRuntime();
   if (!rt) {
      fprintf(stderr, "Cannot allocate QuickJS runtime\n");
      return 1;
   }
   js_std_set_worker_new_context_func(new_context);
   js_std_init_handlers(rt);
   JSContext *ctx = new_context(rt);
   int failed = 1;
   if (ctx) {
      JS_SetModuleLoaderFunc(rt, NULL, js_module_loader, NULL);
      char *args[] = {path, path};
#ifdef _WIN32
      js_std_add_helpers(ctx, 1, args);
#else
      js_std_add_helpers(ctx, 2, args);
#endif
      failed = eval(ctx, init, sizeof(init) - 1, "cp1:init", 1) ||
               eval(ctx, source, len, path, JS_DetectModule(source, len));
      if (!failed) js_std_loop(ctx);
   } else {
      fprintf(stderr, "Cannot allocate QuickJS context\n");
   }
   js_std_free_handlers(rt);
   if (ctx) JS_FreeContext(ctx);
   JS_FreeRuntime(rt);
   return failed;
}
