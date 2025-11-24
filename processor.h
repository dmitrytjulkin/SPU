#pragma once

#include "asm.h"

#define GREEN   "\x1b[32m"
#define COLOR_RESET   "\x1b[0m"

typedef int stack_elem_type;
#define SPEC "%d"

const stack_elem_type CANARY1 = (stack_elem_type) 0xEDA0DEDA;
const stack_elem_type CANARY2 = (stack_elem_type) 0xBABEBABE;
const stack_elem_type POISON = (stack_elem_type) 0xB011B011;

#define RETURN_IF_ERR if (errcode != NO_ERR) return errcode

struct stack_type {
        size_t size;
        size_t capacity;
        stack_elem_type* data;
};

struct processor{
        stack_type stack;
        bytecode_t bytecode;
        int ic;
        stack_type ret_stack;
        stack_elem_type register_array [COUNT_OF_REGS + 1];
};

enum stack_errcodes_type {
        NO_ERR = 0,
        STACK_NULL_ERR = 1,
        STACK_DATA_NULL_ERR = 2,
        NO_SPACE_ERR = 4,
        ILLEGAL_SIZE = 8,
        INCORRECT_INPUT = 16,
        INCORRECT_INPUT_ARG = 32,
        OVERFLOWED = 64,
        CANARY_DIED = 128,
        CANARY_IN_DANGER = 256,
        ERR_OPEN_INPUT_FILE = 512,
        ERR_OPEN_ERR_FILE = 1024,
        POISON_ERROR = 2048,
        DIVISION_BY_ZERO = 4096
};

const int MAXLENGTH = 10;

stack_errcodes_type ExecuteCommands (processor* spu);


void ProcessorInit (processor* cpu);
int* ReadBytecodeFromFile (FILE* ptr);
stack_errcodes_type StackInit (stack_type* stack);


stack_errcodes_type StackResize (stack_type* stack);
stack_errcodes_type StackPush (stack_type* stack, stack_elem_type value);
stack_elem_type StackPop (stack_type* stack, stack_errcodes_type* errcode);
stack_errcodes_type StackAdd (stack_type* stack);
stack_errcodes_type StackSub (stack_type* stack);
stack_errcodes_type StackMul (stack_type* stack);
stack_errcodes_type StackDiv (stack_type* stack);
stack_errcodes_type StackSqrt (stack_type* stack);
stack_errcodes_type StackIn (stack_type* stack);
stack_errcodes_type StackOut (stack_type* stack);
void StackJmp (processor* spu);
void StackJb (processor* spu);
void StackJbe (processor* spu);
void StackJe (processor* spu);
void StackJne (processor* spu);
void StackJae (processor* spu);
void StackJa (processor* spu);
void StackPusr (processor* spu);
void StackPopr (processor* spu);
void StackCall (processor* spu);
void StackRet (processor* spu);


void ProcessorDestroy (processor* spu);
stack_errcodes_type StackDestroy (stack_type* stack);


stack_errcodes_type StackVerify (stack_type* stack, const char* filename,
                                 const char* funcname, int num_string);
stack_errcodes_type StackDump (stack_type* stack, stack_errcodes_type errcode,
                               const char* filename, const char* funcname, int num_string);
stack_errcodes_type PrintStack (stack_type* stack, FILE* fp);
bool IsZero (stack_elem_type a);
void PrintErrcodes (stack_errcodes_type errcode, FILE* fp);


#define PRE_VERIFY                                                                      \
        stack_errcodes_type errcode = NO_ERR;                                           \
                                                                                        \
        if ((errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)    \
                return errcode;                                                         \


#define POST_VERIFY                                                                     \
        if (errcode != NO_ERR &&                                                        \
            (errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)    \
                return errcode;                                                         \

#define DUMP(errcode) StackDump (stack, errcode, __FILE__, __func__, __LINE__)

#define JUMP_WITH_CONDITION(operation)                                  \
        assert (spu != NULL);                                           \
                                                                        \
        stack_errcodes_type errcode = NO_ERR;                           \
                                                                        \
        stack_elem_type a = StackPop (&(spu->stack), &errcode);         \
        stack_elem_type b = StackPop (&(spu->stack), &errcode);         \
                                                                        \
        if (a operation b)                                              \
                StackJmp (spu);                                         \
        else                                                            \
                ++spu->ic;                                              \
                                                                        \
        StackPush (&(spu->stack), b);                                   \
        StackPush (&(spu->stack), a)
