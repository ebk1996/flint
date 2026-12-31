#ifndef FLINT_PERMISSIONS_H
#define FLINT_PERMISSIONS_H

#include <stdbool.h>

typedef struct {
    bool allow_read;
    bool allow_env;
    const char *read_scope; /* Canonical directory boundary, not a string prefix. */
} FlintPermissions;

extern FlintPermissions g_perms;

#endif /* FLINT_PERMISSIONS_H */
