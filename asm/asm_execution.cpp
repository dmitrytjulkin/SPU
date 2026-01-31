#include <stdio.h>
#include <assert.h>
#include <string.h>

const int MAX_CMD_SIZE = 10;
const int SPACE_LENGTH = 1;

#include "asm.h"

void PrintCommandToBytecode (char* input_array, int* inp_arr_index, char* cmd, bytecode_t* bytecode,
                             label_list_t* label_list, label_list_condition is_label_list_filled);

bool ParseLabel             (char* cmd, bytecode_t* bytecode,
                             label_list_t* label_list, label_list_condition is_label_list_filled);

void InputArgForPush  (char* input_array, int* inp_arr_index, bytecode_t* bytecode);
void InputArgForJump  (char* input_array, int* inp_arr_index, bytecode_t* bytecode,
                       label_list_t* label_list, label_list_condition is_label_list_filled);
void InputArgForReg   (char* input_array, int* inp_arr_index, bytecode_t* bytecode);
void InputArgForOpMem (char* input_array, int* inp_arr_index, bytecode_t* bytecode);

void ConvertToBytecode (char* input_array, bytecode_t* bytecode,
                        label_list_t* label_list, label_list_condition is_label_list_filled)
{
    assert (input_array != NULL);
    assert (bytecode != NULL);
    assert (label_list != NULL);

    int inp_arr_index = 0;

    bytecode->size = 0;

    char cmd[MAX_CMD_SIZE] = "";

    while (input_array[inp_arr_index] != '\0') {
        sscanf (input_array + inp_arr_index, "%s ", cmd);

        inp_arr_index += strlen (cmd) + SPACE_LENGTH;

        if (*cmd == '\0') return;

        if (cmd[0] == '/' && cmd[1] == '/') {
            while (input_array[inp_arr_index] != '\n')
                ++inp_arr_index;

            continue;
        }

        if (bytecode->capacity - bytecode->size <= 2)
            ResizeBytecode (bytecode);

        if (ParseLabel (cmd, bytecode, label_list, is_label_list_filled))
            continue;

        PrintCommandToBytecode (input_array, &inp_arr_index, cmd, bytecode,
                                label_list, is_label_list_filled);
    }
}

bool ParseLabel (char* cmd, bytecode_t* bytecode,
                 label_list_t* label_list, label_list_condition is_label_list_filled)
{
    assert (cmd != NULL);
    assert (label_list != NULL);
    assert (bytecode != NULL);

    if (cmd[0] != ':')
        return false;

    int label = 0;
    int label_len = 0;

    sscanf (cmd, ":%d %n", &label, &label_len);

    if (!is_label_list_filled) {
        while ((int) label_list->capacity < label)
            ResizeLabelList (label_list);

        label_list->data[label] = (int) bytecode->size;
    }

    return true;
}

void PrintCommandToBytecode (char* input_array, int* inp_arr_index, char* cmd, bytecode_t* bytecode,
                             label_list_t* label_list, label_list_condition is_label_list_filled)
{
    assert (input_array != NULL);
    assert (inp_arr_index != NULL);
    assert (cmd != NULL);
    assert (bytecode != NULL);
    assert (label_list != NULL);

    for (int n = 0; n < COUNT_OF_CMDS; ++n) {
        if (strcmp (cmd_list[n].cmd, cmd) != 0)
            continue;

        bytecode->data[bytecode->size] = cmd_list[n].code;
        ++bytecode->size;

        switch ((int) cmd_list[n].kind_of_cmd) {
            case FOR_PUSH:
                InputArgForPush (input_array, inp_arr_index, bytecode);
                break;

            case FOR_JUMP:
                InputArgForJump (input_array, inp_arr_index, bytecode,
                                 label_list, is_label_list_filled);
                break;

            case FOR_REG:
                InputArgForReg (input_array, inp_arr_index, bytecode);
                break;

            case FOR_OP_MEM:
                InputArgForOpMem (input_array, inp_arr_index, bytecode);
                break;

            case WITHOUT_ARG:
                break;

            default:
                assert (0);
        }

        break;
    }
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

void InputArgForOpMem (char* input_array, int* inp_arr_index, bytecode_t* bytecode)
{
    assert (input_array != NULL);
    assert (inp_arr_index != NULL);
    assert (bytecode != NULL);

    int op_mem_index = 0;
    int symbols_count = 0;

    sscanf (&input_array[*inp_arr_index], "%d %n", &op_mem_index, &symbols_count);

    *inp_arr_index += symbols_count;

    bytecode->data[bytecode->size] = op_mem_index;
    ++bytecode->size;
}
