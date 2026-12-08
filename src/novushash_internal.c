#include <stdio.h>
#include <stdint.h>
#include "novushash_internal.h"
#include "novushash_hashing.h"

void* hash_free(HashMap* hash_map) {
    // free entries
    if (hash_map->size > 0) {
        for (Entry *e = *hash_map->entries_linked; e != NULL; e = e->next) {
            // free data
            switch (e->value.type) {
                case TYPE_STRING:
                    free(e->value.data.s.string);
                    break;
                case TYPE_COORDS:
                    free(e->value.data.c.coordinates);
                    break;
            }
            // free key
            switch (e->key.type) {
                case TYPE_STRING:
                    free(e->value.data.s.string);
                    break;
                case TYPE_COORDS:
                    free(e->value.data.c.coordinates);
                    break;
            }
            // free entry
            free(e);
        }
    }
    // free entries
    free(hash_map->entries_linked);
    free(hash_map->slots);
    free (hash_map->buckets);
    free(hash_map);
}

// Makes hash_map, if resize_divisor = 0, it is set to default
HashMap* make_hash_map(size_t log2_capacity, HASH_MODE hash_mode, size_t resize_divisor) {
    size_t capacity = (size_t)1 << log2_capacity;

    // calloc hash map
    HashMap *hash_map = calloc(1, sizeof(HashMap));
    if (hash_map == NULL) {
        fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to calloc hash_map\n");
        return NULL;
    }

    // malloc entries linked list
    hash_map->entries_linked = malloc(capacity*sizeof(Entry*));
    if (hash_map->entries_linked == NULL) {
        fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to malloc entries_linked\n");
        hash_free(hash_map);
        return NULL;
    }

    // bucket/slots calloc
    if (hash_mode == LINEAR_PROBE) {
        // slot mode
        hash_map->slots = calloc(capacity*sizeof(Entry*));
        if (hash_map->slots == NULL) {
            fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to calloc slots\n");
            hash_free(hash_map);
            return NULL;
        }
        if (resize_divisor == 0) resize_divisor = NOVUS_HASH_RESIZE_SLOTS;  // set resize to default if needed
    } else {
        // bucket mode
        hash_map->buckets = calloc(capacity*sizeof(Entry*));
        if (hash_map->slots == NULL) {
            fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to calloc buckets\n");
            hash_free(hash_map);
            return NULL;
        }
        if (resize_divisor == 0) resize_divisor = NOVUS_HASH_RESIZE_BUCKETS;  // set resize to default if needed
    }
    // set default
    hash_map->capacity = capacity;
    hash_map->log2_c = log2_capacity;
    hash_map->resize_divisor = resize_divisor;
    hash_map->hash_mode = hash_mode;

    // return
    return hash_map;
}

