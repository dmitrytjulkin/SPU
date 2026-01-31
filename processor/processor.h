#pragma once

#include "../asm/asm.h"
#include "../stack/stack.h"

#define GREEN   "\x1b[32m"
#define COLOR_RESET   "\x1b[0m"

const int MAXLENGTH = 10;
const int OPER_MEMORY_SIZE = 16 * 1024;

struct processor{
        stack_type stack;
        bytecode_t bytecode;
        int pc;
        stack_type ret_stack;
        stack_elem_type register_array [COUNT_OF_REGS + 1];
        stack_elem_type oper_memory[OPER_MEMORY_SIZE];
};

bool IsZero (stack_elem_type a);

void ProcessorInit (processor* cpu);

stack_errcodes_type StackAdd    (stack_type* stack);
stack_errcodes_type StackSub    (stack_type* stack);
stack_errcodes_type StackMul    (stack_type* stack);
stack_errcodes_type StackDiv    (stack_type* stack);
stack_errcodes_type StackSqrt   (stack_type* stack);
stack_errcodes_type StackIn     (stack_type* stack);
stack_errcodes_type StackOut    (stack_type* stack);
void StackJmp   (processor* spu);
void StackJb    (processor* spu);
void StackJbe   (processor* spu);
void StackJe    (processor* spu);
void StackJne   (processor* spu);
void StackJae   (processor* spu);
void StackJa    (processor* spu);
void StackPushr (processor* spu);
void StackPopr  (processor* spu);
void StackCall  (processor* spu);
void StackRet   (processor* spu);
void StackPushm (processor* spu);
void StackPopm  (processor* spu);


void ProcessorDestroy (processor* spu);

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
                ++spu->pc;                                              \
                                                                        \
        StackPush (&(spu->stack), b);                                   \
        StackPush (&(spu->stack), a)
