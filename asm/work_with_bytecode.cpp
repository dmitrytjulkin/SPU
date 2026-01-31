#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "asm.h"

void InitBytecode (bytecode_t* bytecode)
{
    assert (bytecode != NULL);

    bytecode->data = (int *) calloc (INITIAL_CAPACITY, sizeof (int));
    assert (bytecode->data != NULL);

    bytecode->capacity = INITIAL_CAPACITY;
    bytecode->size = 0;
}

void ResizeBytecode (bytecode_t* bytecode)
{
    assert(bytecode != NULL);

    bytecode->capacity *= 2;

    bytecode->data = (int *) realloc (bytecode->data, bytecode->capacity * sizeof (int));
    assert (bytecode->data != NULL);

    for (size_t i = bytecode->size; i < bytecode->capacity; ++i)
        bytecode->data[i] = 0;
}

void PrintBytecode (FILE* output_ptr, bytecode_t* bytecode)
{
    assert (output_ptr != NULL);
    assert (bytecode != NULL);

    fwrite (bytecode->data, sizeof(int), bytecode->size, output_ptr);
}

void DestroyBytecode (bytecode_t* bytecode)
{
    assert (bytecode != NULL);

    free (bytecode->data);
}

void ClearBytecode (bytecode_t* bytecode)
{
    assert(bytecode != NULL);

    for (size_t i = 0; i < bytecode->size; ++i)
        bytecode->data[i] = 0;
}
