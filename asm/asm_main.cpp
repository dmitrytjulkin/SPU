#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <sys/stat.h>

#include "asm.h"

void InputArgForPush (char* input_array, int* inp_arr_index, bytecode_t* bytecode);
void InputArgForJump (char* input_array, int* inp_arr_index, bytecode_t* bytecode,
                      label_list_t* label_list, label_list_condition is_label_list_filled);
void InputArgForReg (char* input_array, int* inp_arr_index, bytecode_t* bytecode);
void PrintWord (char* string);


// TODO realloc: size --> capacity

int main()
{
    FILE* input_ptr = fopen ("factorial.txt", "r");
    FILE* output_ptr = fopen ("bytecode_file.txt", "w");

    assert (input_ptr != NULL);
    assert (output_ptr != NULL);

    bytecode_t bytecode;
    label_list_t label_list;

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

void ConvertToBytecode (char* input_array, bytecode_t* bytecode,
                        label_list_t* label_list, label_list_condition is_label_list_filled)
{
    assert (input_array != NULL);
    assert (bytecode != NULL);
    assert (label_list != NULL);

    int inp_arr_index = 0;

    bytecode->size = 0;

    char cmd[10] = "";

    while (input_array[inp_arr_index] != '\0') {
        sscanf (input_array + inp_arr_index, "%s ", cmd);

        inp_arr_index += strlen (cmd) + 1;

        if (*cmd == '\0') return;

        if (bytecode->size >= bytecode->capacity - 2)
            ResizeBytecode (bytecode);

        if (cmd[0] == ':') {
            int label = 0;
            int label_len = 0;

            sscanf (cmd, ":%d %n", &label, &label_len);

            if (!is_label_list_filled) {
                while ((int) label_list->capacity < label)
                    ResizeLabelList (label_list);

                label_list->data[label] = (int) bytecode->size;
            }

            continue;
        }

        for (int n = 0; n < COUNT_OF_CMDS; ++n) {
            if (strcmp (cmd_list[n].cmd, cmd) != 0)
                continue;

            bytecode->data[bytecode->size] = cmd_list[n].code;
            ++bytecode->size;

            switch ((int) cmd_list[n].kind_of_cmd) {
                case FOR_PUSH:
                    InputArgForPush (input_array, &inp_arr_index, bytecode);

                    break;

                case FOR_JUMP:
                    InputArgForJump (input_array, &inp_arr_index, bytecode,
                                     label_list, is_label_list_filled);

                    break;

                case FOR_REG:
                    InputArgForReg (input_array, &inp_arr_index, bytecode);

                    break;

                case WITHOUT_ARG:
                    break;

                default:
                    assert (0);

                    break;
            }

            break;
        }
    }
}

char* ReadInput (FILE* input)
{
    assert (input != NULL);

    struct stat input_data = {};

    fstat (fileno(input), &input_data);
    size_t size = (size_t) input_data.st_size;

    char* input_array = (char *) calloc (size + 10, sizeof(char));

    fread (input_array, sizeof (char), size, input);

    return input_array;
}

void InputArgForPush (char* input_array, int* inp_arr_index, bytecode_t* bytecode)
{
    assert (input_array != NULL);
    assert (inp_arr_index != NULL);
    assert (bytecode != NULL);

    int arg = 0;
    int arg_len = 0;

    sscanf (&input_array[*inp_arr_index], "%d %n", &arg, &arg_len);

    *inp_arr_index += arg_len;

    *(bytecode->data + bytecode->size) = arg;

    ++bytecode->size;
}

void InputArgForJump (char* input_array, int* inp_arr_index, bytecode_t* bytecode,
                      label_list_t* label_list, label_list_condition is_label_list_filled)
{
    assert (input_array != NULL);
    assert (inp_arr_index != NULL);
    assert (bytecode != NULL);
    assert (label_list != NULL);

    int label = 0;
    int label_len = 0;

    sscanf (&input_array[*inp_arr_index], " :%d %n", &label, &label_len);

    *inp_arr_index += label_len;

    if (is_label_list_filled) {
        bytecode->data[bytecode->size] = (int) label_list->data[label];
    }

    ++bytecode->size;
}

void InputArgForReg (char* input_array, int* inp_arr_index, bytecode_t* bytecode)
{
    assert (input_array != NULL);
    assert (inp_arr_index != NULL);
    assert (bytecode != NULL);

    char reg[10] = "";

    sscanf (&input_array[*inp_arr_index], "%s ", reg);

    *inp_arr_index += strlen (reg) + 1;

    for (int k = 1; k <= COUNT_OF_REGS; ++k) {
        if (strcmp (reg, reg_list[k].cmd) != 0)
            continue;

        bytecode->data[bytecode->size] = reg_list[k].code;
        ++bytecode->size;

        break;
    }
}
