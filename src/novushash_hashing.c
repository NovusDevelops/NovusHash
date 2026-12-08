#include <stdio.h>
#include <stdint.h>
#include "novushash_hashing.h"

// https://matthias-research.github.io/pages/publications/tetraederCollision.pdf?utm_source - Old method used in prior projects
// https://link.springer.com/content/pdf/10.1007/978-1-4842-7185-8_41.pdf - Cool paper on spacial hashing (New method)

static inline Hash mix(Hash x) {
#if NOVUS_HASH_BITS == 64
    // Split mix 64 - 64bit
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;

#elif NOVUS_HASH_BITS == 32
    // MurmurHash3's fmix32
    x ^= x >> 16;
    x *= 0x85ebca6bU;
    x ^= x >> 13;
    x *= 0xc2b2ae35U;
    x ^= x >> 16;
#endif

return x;
}

// hashing (int)
inline Hash hash_string(int i) {
    Hash h = mix((Hash)i);
}

// hashing (float)
inline Hash hash_float(float f) {
    if (f == 0.0f)
        return 0;
    union {
        float f;
        uint32_t bits;
    } u = { .f = f };
    return mix((Hash)u.bits);
}

// hashing (double)
inline Hash hash_double(double d) {
    if (d == 0.0)
        return 0;

    union {
        double d;
        uint64_t bits;
    } u = { .d = d };

#if NOVUS_HASH_BITS == 64
    return mix(u.bits);

#elif NOVUS_HASH_BITS == 32
    Hash h = mix((Hash)(u.bits >> 32));
    return mix(h + (Hash)u.bits);
#endif
}

// Spatial hashing (string)
inline Hash hash_string(char *s) {
    Hash h = 0;
    for (size_t i=0; s[i] != '\0'; i++) {
        h = mix((Hash)s[i] + h);
    }
    return h;
}

// Spatial hashing (coords)
inline Hash hash_coords(int *c, size_t size) {
    Hash h = 0;
    for (size_t i=0; i<size; i++) {
        h = mix(c[i] + h);
    }
    return h;
}

// hashing (pointer)
inline Hash hash_ptr(const void *p) {
    return mix((Hash)(uintptr_t)p);
}



