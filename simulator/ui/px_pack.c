#include "px_pack.h"
#include <string.h>
#include "px_pack_want.h"

const uint8_t px_pack_want[8] = PX_PACK_WANT;
static const uint8_t *pack;

void px_art_pack(const uint8_t *art, size_t len);
void px_fonts_pack(void);
void bc_pack(const uint8_t *city, size_t len);

size_t px_pack_fits(const uint8_t *head, const uint8_t id[8], size_t cap)
{
    if (memcmp(head, "BIRBPACK", 8) || px_rd16(head + 8) != 1 || memcmp(head + 16, id, 8)) return 0;
    size_t len = px_rd32(head + 12), count = px_rd16(head + 10);
    return len <= cap && len >= PX_PACK_HEAD + 16 * count ? len : 0;
}

const uint8_t *px_pack_find(const char *name, size_t *len)
{
    char want[8] = { 0 };
    if (len) *len = 0;
    if (!pack) return NULL;
    strncpy(want, name, sizeof want);
    size_t all = px_rd32(pack + 12), count = px_rd16(pack + 10);
    for (size_t i = 0; i < count; i++) {
        const uint8_t *e = pack + PX_PACK_HEAD + 16 * i;
        size_t off = px_rd32(e + 8), n = px_rd32(e + 12);
        if (memcmp(e, want, 8) || off > all || n > all - off) continue;
        if (len) *len = n;
        return pack + off;
    }
    return NULL;
}

bool px_pack_use(const uint8_t *base, size_t cap)
{
    size_t n;
    pack = base && cap >= PX_PACK_HEAD && px_pack_fits(base, px_pack_want, cap) ? base : NULL;
    const uint8_t *p = px_pack_find("art", &n);
    px_art_pack(p, n);
    p = px_pack_find("city", &n);
    bc_pack(p, n);
    px_fonts_pack();
    return pack != NULL;
}

bool px_pack_ok(void) { return pack != NULL; }
