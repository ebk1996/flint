#define _XOPEN_SOURCE 700
#include "permissions.h"
#include "quickjs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool path_is_within_scope(const char *resolved_path, const char *resolved_scope) {
    size_t scope_len = strlen(resolved_scope);
    if (strcmp(resolved_path, resolved_scope) == 0) return true;
    if (scope_len == 1 && resolved_scope[0] == '/') return resolved_path[0] == '/';
    return strncmp(resolved_path, resolved_scope, scope_len) == 0 &&
           (resolved_path[scope_len] == '/' || resolved_path[scope_len] == '\0');
}

static JSValue flint_read_text(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    if (!g_perms.allow_read) {
        return JS_ThrowTypeError(ctx, "PermissionDenied: fs.readText requires --allow-read");
    }

    const char *path = JS_ToCString(ctx, argv[0]);
    if (!path) return JS_EXCEPTION;

    char *resolved_path = realpath(path, NULL);
    if (!resolved_path) {
        JSValue err = JS_ThrowTypeError(ctx, "NotFound: cannot resolve requested path");
        JS_FreeCString(ctx, path);
        return err;
    }

    if (g_perms.read_scope) {
        char *resolved_scope = realpath(g_perms.read_scope, NULL);
        if (!resolved_scope || !path_is_within_scope(resolved_path, resolved_scope)) {
            free(resolved_scope);
            free(resolved_path);
            JS_FreeCString(ctx, path);
            return JS_ThrowTypeError(ctx, "PermissionDenied: resolved path is outside --allow-read scope");
        }
        free(resolved_scope);
    }

    FILE *f = fopen(resolved_path, "rb");
    if (!f) {
        JSValue err = JS_ThrowTypeError(ctx, "NotFound: cannot open requested file");
        free(resolved_path);
        JS_FreeCString(ctx, path);
        return err;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f); free(resolved_path); JS_FreeCString(ctx, path);
        return JS_ThrowTypeError(ctx, "ReadError: unable to seek file");
    }
    long len = ftell(f);
    if (len < 0 || len > 16 * 1024 * 1024 || fseek(f, 0, SEEK_SET) != 0) {
        fclose(f); free(resolved_path); JS_FreeCString(ctx, path);
        return JS_ThrowTypeError(ctx, "ReadError: file is too large or unreadable (16 MiB limit)");
    }

    char *buf = malloc((size_t)len + 1);
    if (!buf) {
        fclose(f); free(resolved_path); JS_FreeCString(ctx, path);
        return JS_ThrowOutOfMemory(ctx);
    }
    size_t read_bytes = fread(buf, 1, (size_t)len, f);
    bool failed = ferror(f);
    fclose(f);
    free(resolved_path);
    JS_FreeCString(ctx, path);
    if (failed) {
        free(buf);
        return JS_ThrowTypeError(ctx, "ReadError: file read failed");
    }

    JSValue str = JS_NewStringLen(ctx, buf, read_bytes);
    free(buf);
    return str;
}

static JSValue flint_env_get(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    if (!g_perms.allow_env) {
        return JS_ThrowTypeError(ctx, "PermissionDenied: env.get requires --allow-env");
    }

    const char *key = JS_ToCString(ctx, argv[0]);
    if (!key) return JS_EXCEPTION;
    const char *val = getenv(key);
    JS_FreeCString(ctx, key);
    return val ? JS_NewString(ctx, val) : JS_UNDEFINED;
}

void flint_register_globals(JSContext *ctx) {
    JSValue global = JS_GetGlobalObject(ctx);
    JSValue flint_obj = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, flint_obj, "version", JS_NewString(ctx, "0.1.0"));

    JSValue fs_obj = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, fs_obj, "readText",
        JS_NewCFunction(ctx, flint_read_text, "readText", 1));
    JS_SetPropertyStr(ctx, flint_obj, "fs", fs_obj);

    JSValue env_obj = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, env_obj, "get",
        JS_NewCFunction(ctx, flint_env_get, "get", 1));
    JS_SetPropertyStr(ctx, flint_obj, "env", env_obj);

    JS_SetPropertyStr(ctx, global, "Flint", flint_obj);
    JS_FreeValue(ctx, global);
}
