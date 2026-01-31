#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <sys/stat.h>

#include "asm.h"

// TODO realloc: size --> capacity

int main()
{
    FILE* input_ptr = fopen ("factorial.txt", "r");
    assert (input_ptr != NULL);

    FILE* output_ptr = fopen ("bytecode_file.txt", "w");
    assert (output_ptr != NULL);

    bytecode_t bytecode = {};
    label_list_t label_list = {};

    InitBytecode (&bytecode);
    InitLabelList (&label_list);
    printf (GREEN "passed initializing bytecode and label list\n" COLOR_RESET);

    char* input_array = ReadInput (input_ptr);

    ConvertToBytecode (input_array, &bytecode, &label_list, LABEL_LIST_NOT_FILLED);

    ClearBytecode (&bytecode);

    ConvertToBytecode (input_array, &bytecode, &label_list, LABEL_LIST_FILLED);
    printf (GREEN "passed converting input file into bytecode\n" COLOR_RESET);

    PrintBytecode(output_ptr, &bytecode);
    printf (GREEN "passed printing bytecode into bytecode_file\n" COLOR_RESET);

    DestroyBytecode (&bytecode);
    DestroyLabelList (&label_list);

    fclose (input_ptr);
    fclose (output_ptr);

    free (input_array);
}

char* ReadInput (FILE* input)
{
    assert (input != NULL);

    struct stat input_data = {};

    fstat (fileno(input), &input_data);
    size_t size = (size_t) input_data.st_size;

    char* input_array = (char *) calloc (size + EXTRA_SIZE, sizeof(char));
    assert (input_array != NULL);

    fread (input_array, sizeof (char), size, input);

    return input_array;
}
