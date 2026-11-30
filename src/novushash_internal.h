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

typedef Hash (*HashFunction)(const void *);


typedef enum {
    TYPE_EMPTY,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_STRING,
    TYPE_PTR,
    TYPE_COORDS
} ValueType;

typedef struct {
    int *coordinates;
    int size;
} Coordinates;

typedef union {
    int i;
    float f;
    double d;
    char *s;
    uintptr_t p;
    Coordinates c;
} ValueData;

typedef struct {
    ValueData data;
    ValueType type;
} Value;

typedef struct {
    int *coordinates;
    int size;
} Coordinates;

typedef struct Key {
    ValueData key;
    ValueType type;

    HashFunction hash_function;  // for rehashing on resize purposes.

    Key *next;  // for link listing for key inserection
    Key *prev;
} Key;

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



HashMap* createHashMap(int size_power);  // what power of 2 for starting size  
bool removeKey(ValueData key, ValueType key_type);




#endif
