#include <stdio.h>

#include "asm.h"

cmds_t cmd_list[] = {
        {"-",     LABEL, FOR_LABEL},
        {"HLT",   HLT,   WITHOUT_ARG},
        {"PUSH",  PUSH,  FOR_PUSH},
        {"ADD",   ADD,   WITHOUT_ARG},
        {"SUB",   SUB,   WITHOUT_ARG},
        {"MUL",   MUL,   WITHOUT_ARG},
        {"DIV",   DIV,   WITHOUT_ARG},
        {"SQRT",  SQRT,  WITHOUT_ARG},
        {"IN",    IN,    WITHOUT_ARG},
        {"OUT",   OUT,   WITHOUT_ARG},
        {"JMP",   JMP,   FOR_JUMP},
        {"JB",    JB,    FOR_JUMP},
        {"JBE",   JBE,   FOR_JUMP},
        {"JE",    JE,    FOR_JUMP},
        {"JNE",   JNE,   FOR_JUMP},
        {"JAE",   JAE,   FOR_JUMP},
        {"JA",    JA,    FOR_JUMP},
        {"PUSHR", PUSHR, FOR_REG},
        {"POPR",  POPR,  FOR_REG},
        {"PUSHM", PUSHM, FOR_OP_MEM},
        {"POPM",  POPM,  FOR_OP_MEM},
        {"CALL",  CALL,  FOR_JUMP},
        {"RET",   RET,   WITHOUT_ARG}
};

cmds_t reg_list[] = {
        {"NOT_A_REG", NOT_A_REG},
        {"RAX",       RAX},
        {"RBX",       RBX},
        {"RCX",       RCX},
        {"RDX",       RDX},
        {"RSP",       RSP},
        {"RBP",       RBP},
        {"RSI",       RSI},
        {"RDI",       RDI}
};
