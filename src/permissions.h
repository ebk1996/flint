#ifndef FLINT_PERMISSIONS_H
#define FLINT_PERMISSIONS_H

#include <stdbool.h>

typedef struct {
    bool allow_read;
    bool allow_write;
    bool allow_env;
    bool allow_net;
    const char *read_scope;   /* Optional prefix restriction (e.g. "./data") */
} FlintPermissions;

extern FlintPermissions g_perms;

#endif /* FLINT_PERMISSIONS_H */
