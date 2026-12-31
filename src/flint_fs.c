#include "permissions.h"
#include "quickjs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static JSValue flint_read_text(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    if (!g_perms.allow_read) {
        return JS_ThrowTypeError(ctx,
            "PermissionDenied: fs.readText requires --allow-read");
    }

    const char *path = JS_ToCString(ctx, argv[0]);
    if (!path) return JS_EXCEPTION;

    if (g_perms.read_scope &&
        strncmp(path, g_perms.read_scope, strlen(g_perms.read_scope)) != 0) {
        JS_FreeCString(ctx, path);
        return JS_ThrowTypeError(ctx,
            "PermissionDenied: path is outside --allow-read scope");
    }

    FILE *f = fopen(path, "rb");
    if (!f) {
        JSValue err = JS_ThrowTypeError(ctx, "NotFound: cannot open '%s'", path);
        JS_FreeCString(ctx, path);
        return err;
    }

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc((size_t)len + 1);
    if (!buf) {
        fclose(f);
        JS_FreeCString(ctx, path);
        return JS_ThrowOutOfMemory(ctx);
    }

    size_t read_bytes = fread(buf, 1, (size_t)len, f);
    buf[read_bytes] = '\0';
    fclose(f);
    JS_FreeCString(ctx, path);

    JSValue str = JS_NewStringLen(ctx, buf, read_bytes);
    free(buf);
    return str;
}

static JSValue flint_env_get(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    if (!g_perms.allow_env) {
        return JS_ThrowTypeError(ctx,
            "PermissionDenied: env.get requires --allow-env");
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
