#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Automatically select hash type (64bit or 32bit) */
#ifndef NOVUS_HASH_BITS
    #if UINTPTR_MAX == UINT64_MAX
        #define NOVUS_HASH_BITS 64
    #elif UINTPTR_MAX == UINT32_MAX
        #define NOVUS_HASH_BITS 32
    #else
        #error "Unsupported architecture"
    #endif
#endif

#if NOVUS_HASH_BITS == 64
    typedef uint64_t Hash;
#elif NOVUS_HASH_BITS == 32
    typedef uint32_t Hash;
#else
    #error "Unsupported hash size"
#endif

#ifndef NOVUS_HASH_RESIZE_SLOTS
    #define NOVUS_HASH_RESIZE_SLOTS 2
#endif

#ifndef NOVUS_HASH_RESIZE_BUCKETS
    #define NOVUS_HASH_RESIZE_BUCKETS 1
#endif

typedef Hash (*HashFunction)(const void *);

typedef enum {
    LINEAR_PROBE, // (Recommended to rescale at 50%)
    BUCKET_PROBE,  // rescales at 100%
    BUCKET_HASH // recommended to rescale at 50%
} HASH_MODE;


typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_STRING,
    TYPE_COORDS,
    TYPE_PTR,
    TYPE_EMPTY,
} ValueType;

typedef struct {
    int *coordinates;
    int size;
} Coordinates;

typedef struct {
    char* string;
    size_t size;
} String;

typedef union {
    int i;
    float f;
    double d;
    String s;
    uintptr_t p;
    Coordinates c;
} ValueData;

typedef struct {
    ValueData data;
    ValueType type;
} Value;

typedef struct Key {
    ValueData key;
    ValueType type;
    HashFunction hash_function;  // for rehashing on resize purposes.
    // Key *next;  // for link listing for key inserection
    // Key *prev;
} Key;

typedef struct {
    Hash hash;
    Key key;
    Value value;
    Entry *next;
    Entry *prev;
} Entry;

typedef struct {
    Entry *entries;
    size_t size;
    size_t capacity;
} Bucket;

typedef struct { 
    Entry **entries_linked;

    Entry **slots;  // if on Slot mode (1/Linear probe)
    Bucket *buckets;  // if on Bucket mode (2,3)

    size_t size;
    size_t capacity;
    size_t log2_c;  // for double hashing
    size_t resize_divisor;
    HASH_MODE hash_mode;
} HashMap;



HashMap* createHashMap(size_t size_power);  // what power of 2 for starting size  
bool removeKey(ValueData key, ValueType key_type);




#endif
