#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "processor.h"

stack_errcodes_type StackAdd (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);
    stack_elem_type b = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    errcode = StackPush (stack, b + a);

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackSub (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);
    stack_elem_type b = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    errcode = StackPush (stack, b - a);

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackMul (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);
    stack_elem_type b = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    errcode = StackPush (stack, a * b);

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackDiv (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);
    stack_elem_type b = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    if (IsZero(a)) {
        DUMP (DIVISION_BY_ZERO);
        printf ("Program ended with error code %d\n", DIVISION_BY_ZERO);
        printf ("Division by zero\n");
        return DIVISION_BY_ZERO;
    }

    StackPush(stack, b / a);

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackSqrt (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    StackPush (stack, (int) sqrt(a));

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackIn (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = 0;

    printf ("enter your number: ");

    scanf ("%d", &a);

    printf ("\n");

    StackPush (stack, a);

    POST_VERIFY;

    return NO_ERR;
}

stack_errcodes_type StackOut (stack_type* stack)
{
    PRE_VERIFY;

    stack_elem_type a = StackPop (stack, &errcode);

    RETURN_IF_ERR;

    printf ("pop out: [" SPEC "]\n", a);

    POST_VERIFY;

    return NO_ERR;
}

void StackJmp (processor* spu)
{
    assert (spu != NULL);

    spu->pc = spu->bytecode.data[spu->pc];
}

void StackJb (processor* spu)
{
    JUMP_WITH_CONDITION (<);
}

void StackJbe (processor* spu)
{
    JUMP_WITH_CONDITION (<=);
}

void StackJe (processor* spu)
{
    JUMP_WITH_CONDITION (==);
}

void StackJne (processor* spu)
{
    JUMP_WITH_CONDITION (!=);
}

void StackJae (processor* spu)
{
    JUMP_WITH_CONDITION (>=);
}

void StackJa (processor* spu)
{
    JUMP_WITH_CONDITION (>);
}

void StackPushr (processor* spu)
{
    assert (spu != NULL);

    stack_elem_type index = spu->bytecode.data[spu->pc];
    StackPush (&(spu->stack), spu->register_array[index]);

    ++spu->pc;
}

void StackPopr (processor* spu)
{
    assert (spu != NULL);

    stack_errcodes_type errcode = NO_ERR;
    stack_elem_type a = StackPop (&(spu->stack), &errcode);

    stack_elem_type index = spu->bytecode.data[spu->pc];
    spu->register_array[index] = a;

    ++spu->pc;
}

void StackPushm (processor* spu)
{
    assert (spu != NULL);

    stack_elem_type index = spu->bytecode.data[spu->pc];
    StackPush (&(spu->stack), spu->oper_memory[index]);

    ++spu->pc;
}

void StackPopm (processor* spu)
{
    assert (spu != NULL);

    stack_errcodes_type errcode = NO_ERR;
    stack_elem_type a = StackPop (&(spu->stack), &errcode);

    stack_elem_type index = spu->bytecode.data[spu->pc];
    spu->oper_memory[index] = a;

    ++spu->pc;
}

void StackCall (processor* spu)
{
    assert (spu != NULL);

    StackPush (&(spu->ret_stack), spu->pc + 1);

    StackJmp (spu);
}

void StackRet (processor* spu)
{
    assert (spu != NULL);

    stack_errcodes_type errcode = NO_ERR;

    spu->pc = StackPop (&(spu->ret_stack), &errcode);
}
