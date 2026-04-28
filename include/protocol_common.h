#ifndef PROTOCOL_COMMON_H
#define PROTOCOL_COMMON_H

#include <stdint.h>
#include <stdio.h>

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

static inline void protocol_banner(const char *name)
{
    printf("\n=== %s Example ===\n", name);
}

static inline void protocol_step(const char *message)
{
    printf("[step] %s\n", message);
}

#endif
