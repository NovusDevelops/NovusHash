#include <stdio.h>
#include <stdint.h>
#include "novushash_internal.h"
#include "novushash_hashing.h"

void* hash_free(HashMap* hash_map) {
    // free entries
    if (hash_map->size > 0) {
        for (Entry *e = *hash_map->entries_linked; e != NULL; e = e->next) {
            if (e->value.type == TYPE_STRING)
        }
    }
}

HashMap* make_has_hmap(size_t log2_capacity, HASH_MODE hash_mode, size_t resize_divisor) {
    size_t capacity = (size_t)1 << log2_capacity;

    // calloc hash map
    HashMap *hash_map = calloc(1, sizeof(HashMap));
    if (hash_map == NULL) {
        fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to calloc hash_map\n");
    }

    // malloc entries linked list
    hash_map->entries_linked = malloc(capacity*sizeof(Entry*));
    if (hash_map->entries_linked == NULL) {
        fprintf(stderr, "NovusHash, Error! novushash_internal.c, (make_has_hmap), failed to calloc hash_map\n");
    }

    // bukcet/slots calloc
    if (hash_mode == LINEAR_PROBE) {
        hash_map->slots = malloc(capacity*sizeof(Entry*));
    } else {
        
    }

}

