/* The simulator's art pack: the file the build made, read whole. PX_PACK=<file> uses another,
 * and PX_PACK=none runs without one, as a board whose pack is missing would. */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "px_pack.h"

static inline void sim_pack_load(void)
{
    const char *path = getenv("PX_PACK") ? getenv("PX_PACK") : PX_PACK_FILE;
    FILE *f = strcmp(path, "none") ? fopen(path, "rb") : NULL;
    if (!f) { px_pack_use(NULL, 0); return; }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    rewind(f);
    uint8_t *pack = malloc((size_t)n);
    if (fread(pack, 1, (size_t)n, f) != (size_t)n || !px_pack_use(pack, (size_t)n))
        fprintf(stderr, "%s is not the art pack this build expects\n", path);
    fclose(f);
}
