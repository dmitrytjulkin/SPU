#pragma once

#define GREEN "\x1b[32m"
#define COLOR_RESET "\x1b[0m"

struct bytecode_t {
    int* data;
    size_t size;
    size_t capacity;
};

struct label_list_t {
    int* data;
    size_t capacity;
};

const int INITIAL_CAPACITY = 10;
const int EXTRA_SIZE = 10;

enum cmd_kind {
        FOR_LABEL   = -1,
        WITHOUT_ARG = 0,
        FOR_PUSH    = 1,
        FOR_JUMP    = 2,
        FOR_REG     = 3,
        FOR_OP_MEM  = 4
};

struct cmds_t{
    const char* cmd;
    int code;
    cmd_kind kind_of_cmd;
};

enum cmd_codes {
        LABEL = -1,
        HLT   = 0,
        PUSH  = 1,
        ADD   = 2,
        SUB   = 3,
        MUL   = 4,
        DIV   = 5,
        SQRT  = 6,
        IN    = 7,
        OUT   = 8,
        JMP   = 9,
        JB    = 10,
        JBE   = 11,
        JE    = 12,
        JNE   = 13,
        JA    = 14,
        JAE   = 15,
        PUSHR = 16,
        POPR  = 17,
        PUSHM = 18,
        POPM  = 19,
        CALL  = 20,
        RET   = 21
};

enum register_codes {
        NOT_A_REG = 0,
        RAX       = 1,
        RBX       = 2,
        RCX       = 3,
        RDX       = 4,
        RSP       = 5,
        RBP       = 6,
        RSI       = 7,
        RDI       = 8
};


enum label_list_condition {
        LABEL_LIST_NOT_FILLED = 0,
        LABEL_LIST_FILLED     = 1,
};

extern cmds_t cmd_list[];
extern cmds_t reg_list[];

const int COUNT_OF_CMDS = 23;
const int COUNT_OF_REGS = 8;


char* ReadInput (FILE* input);

void ConvertToBytecode (char* input_array, bytecode_t* bytecode,
                        label_list_t* label_list, label_list_condition is_label_list_filled);

void InitBytecode    (bytecode_t* bytecode);
void ResizeBytecode  (bytecode_t* bytecode);
void PrintBytecode   (FILE* output_ptr, bytecode_t* bytecode);
void DestroyBytecode (bytecode_t* bytecode);
void ClearBytecode   (bytecode_t* bytecode);

void InitLabelList    (label_list_t* label_list);
void ResizeLabelList  (label_list_t* label_list);
void DestroyLabelList (label_list_t* label_list);
