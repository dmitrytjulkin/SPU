#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/stat.h>

#include "processor.h"

void ProcessorInit (processor* spu)
{
    FILE* ptr_to_bytecode_file = fopen ("bytecode_file.txt", "r");

    assert (spu != NULL);
    assert (ptr_to_bytecode_file != NULL);

    spu->bytecode.data =  ReadBytecodeFromFile (ptr_to_bytecode_file);

    fclose (ptr_to_bytecode_file);

    StackInit (&(spu->stack));

    spu->ic = 0;

    for (int i = 0; i < COUNT_OF_REGS + 1; ++i)
        spu->register_array[i] = 0;

    StackInit (&(spu->ret_stack));
}

// TODO verify for fileno, fstat;
int* ReadBytecodeFromFile (FILE* ptr)
{
    assert (ptr != NULL);

    struct stat input_data = {};

    fstat (fileno(ptr), &input_data);
    size_t size = (size_t) input_data.st_size;

    int* input_array = (int *) calloc (size + 1, sizeof (int));

    fread (input_array, sizeof (int), size, ptr);

    return input_array;
}
