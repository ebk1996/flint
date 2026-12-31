#include "permissions.h"
#include "quickjs.h"
#include "quickjs-libc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FlintPermissions g_perms = {0};

void flint_register_globals(JSContext *ctx);

static char *read_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long len = ftell(f);
    if (len < 0 || len > 16 * 1024 * 1024) { fclose(f); return NULL; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    char *buf = malloc((size_t)len + 1);
    if (!buf) { fclose(f); return NULL; }
    size_t read_bytes = fread(buf, 1, (size_t)len, f);
    if (ferror(f)) { free(buf); fclose(f); return NULL; }
    buf[read_bytes] = '\0';
    fclose(f);
    if (out_len) *out_len = read_bytes;
    return buf;
}

int main(int argc, char **argv) {
    const char *script = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--allow-read") == 0) {
            g_perms.allow_read = true;
        } else if (strncmp(argv[i], "--allow-read=", 13) == 0) {
            g_perms.allow_read = true;
            g_perms.read_scope = argv[i] + 13;
        } else if (strcmp(argv[i], "--allow-env") == 0) {
            g_perms.allow_env = true;
        } else if (strcmp(argv[i], "run") == 0 && i + 1 < argc) {
            script = argv[++i];
        } else {
            script = argv[i];
        }
    }

    if (!script) {
        fprintf(stderr, "Usage: flint [--allow-read[=path]] [--allow-env] run <script.js>\n");
        fprintf(stderr, "  --allow-read[=path]   Allow Flint.fs.readText; optional canonical directory scope\n");
        fprintf(stderr, "  --allow-env           Allow Flint.env.get\n");
        return 1;
    }

    size_t len = 0;
    char *code = read_file(script, &len);
    if (!code) {
        fprintf(stderr, "flint: cannot read '%s' (missing, unreadable, or larger than 16 MiB)\n", script);
        return 1;
    }

    JSRuntime *rt = JS_NewRuntime();
    if (!rt) {
        fprintf(stderr, "flint: unable to create JavaScript runtime\n");
        free(code);
        return 1;
    }
    JS_SetMemoryLimit(rt, 64 * 1024 * 1024);
    JS_SetMaxStackSize(rt, 512 * 1024);
    JSContext *ctx = JS_NewContext(rt);
    if (!ctx) {
        fprintf(stderr, "flint: unable to create JavaScript context\n");
        free(code);
        JS_FreeRuntime(rt);
        return 1;
    }

    js_std_init_handlers(rt);
    js_init_module_std(ctx, "std");
    js_std_add_helpers(ctx, argc, argv);
    flint_register_globals(ctx);

    JSValue val = JS_Eval(ctx, code, len, script, JS_EVAL_TYPE_MODULE);
    if (JS_IsException(val)) {
        js_std_dump_error(ctx);
        JS_FreeValue(ctx, val);
        free(code);
        JS_FreeContext(ctx);
        JS_FreeRuntime(rt);
        return 1;
    }

    JS_FreeValue(ctx, val);
    js_std_loop(ctx);

    free(code);
    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);
    return 0;
}
