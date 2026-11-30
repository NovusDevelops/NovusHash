#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Automatically select hash type (64bit or 32bit) */
#ifndef HASH_BITS
    #if UINTPTR_MAX == UINT64_MAX
        #define HASH_BITS 64
    #elif UINTPTR_MAX == UINT32_MAX
        #define HASH_BITS 32
    #else
        #error "Unsupported architecture"
    #endif
#endif

#if HASH_BITS == 64
    typedef uint64_t Hash;
#elif HASH_BITS == 32
    typedef uint32_t Hash;
#else
    #error "Unsupported hash size"
#endif

typedef enum {
    TYPE_EMPTY,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_STRING,
    TYPE_PTR
} ValueType;

typedef union {
    int i;
    float f;
    double d;
    char *s;
    uintptr_t p;
} ValueData;

typedef struct {
    ValueData data;
    ValueType type;
} Value;

typedef Value Key;

typedef struct {
    Hash hash;
    Key key;
    Value value;
} Entry;

typedef struct {
    Entry *entries;
    size_t size;
    size_t capacity;
} Bucket;

typedef struct {
    Bucket *buckets;
    size_t size;
    size_t capacity;
} HashMap;

#endif