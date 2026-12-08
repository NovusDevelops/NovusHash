#ifndef NOVUSHASH_HASHING_H
#define NOVUSHASH_HASHING_H

#include "novushash_internal.h"

Hash hash_int(int i);
Hash hash_float(float f);
Hash hash_double(double d);
Hash hash_string(char *s);
Hash hash_coords(int *coordinates, size_t size);
Hash hash_ptr(const void *pointer);

#endif
