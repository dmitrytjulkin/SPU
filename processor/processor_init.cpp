#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/stat.h>

#include "processor.h"

int* ReadBytecodeFromFile (FILE* ptr);

void ProcessorInit (processor* spu)
{
    assert (spu != NULL);

    FILE* ptr_to_bytecode_file = fopen ("bytecode_file.txt", "r");
    assert (ptr_to_bytecode_file != NULL);

    spu->bytecode.data = ReadBytecodeFromFile (ptr_to_bytecode_file);

    fclose (ptr_to_bytecode_file);

    StackInit (&(spu->stack));

    StackInit (&(spu->ret_stack));
}

int* ReadBytecodeFromFile (FILE* ptr)
{
    assert (ptr != NULL);

    struct stat input_data = {};

    fstat (fileno(ptr), &input_data);
    size_t size = (size_t) input_data.st_size;

    int* input_array = (int *) calloc (size + 1, sizeof (int));
    assert (input_array != NULL);

    fread (input_array, sizeof (int), size, ptr);

    return input_array;
}
