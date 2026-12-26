#include "pixeon/crypto.h"
size_t px_room_normalise(const char *in, char out[21])
{
    size_t n = 0;
    int gap = 0;
    while (*in == ' ' || *in == '\t' || *in == '\n' || *in == '\r') in++;
    for (; *in && n < 20; in++) {
        unsigned char c = (unsigned char)*in;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') { gap = 1; continue; }
        if (gap) { out[n++] = '-'; gap = 0; if (n == 20) break; }
        out[n++] = (char)(c >= 'A' && c <= 'Z' ? c + 32 : c);
    }
    out[n] = 0;
    return n;
}
