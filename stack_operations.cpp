#include <stdio.h>
#include <string.h>
#include <math.h>
#include <assert.h>

#include "processor.h"

// TODO need a lot of verify
// TODO e.g. JB requires at least 2 elems in stack

stack_errcodes_type StackResize (stack_type* stack) {
    PRE_VERIFY;

    stack->capacity += 10;

    stack->data = (stack_elem_type*) realloc (stack->data, (stack->capacity + 2) * sizeof(stack_elem_type));

    for (size_t i = stack->size + 1; i <= stack->capacity; ++i)
        stack->data[i] = POISON;

    stack->data[stack->capacity + 1] = CANARY2;

    if ((errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)
            return errcode;

    return NO_ERR;
}

stack_errcodes_type StackPush (stack_type* stack, stack_elem_type value)
{
    PRE_VERIFY;

    if (stack->size == stack->capacity - 1)
        errcode = StackResize (stack);

    ++stack->size;
    stack->data[stack->size] = value;

    POST_VERIFY;

    return NO_ERR;
}

stack_elem_type StackPop (stack_type* stack, stack_errcodes_type* errcode)
{
    if ((*errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)
        return 0;

    if (stack->size == 0) {
        DUMP (CANARY_IN_DANGER);
        printf ("Program ended with error code %d\n", CANARY_IN_DANGER);
        printf ("Canary is about to be changed\n");
        *errcode = CANARY_IN_DANGER;

        return 0;
    }

    stack_elem_type last_elem = stack->data[stack->size];

    stack->data[stack->size] = POISON;
    --stack->size;

    if ((*errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)
        return 0;

    return last_elem;
}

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

    spu->ic = spu->bytecode.data[spu->ic];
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

void StackPusr (processor* spu)
{
    assert (spu != NULL);

    stack_elem_type cmd = spu->bytecode.data[spu->ic];

    stack_elem_type a = spu->register_array[cmd];

    StackPush (&(spu->stack), a);

    ++spu->ic;
}

void StackPopr (processor* spu)
{
    assert (spu != NULL);

    stack_errcodes_type errcode = NO_ERR;

    stack_elem_type a = StackPop (&(spu->stack), &errcode);

    stack_elem_type cmd = spu->bytecode.data[spu->ic];

    spu->register_array[cmd] = a;

    ++spu->ic;
}

void StackCall (processor* spu)
{
    assert (spu != NULL);

    StackPush (&(spu->ret_stack), spu->ic + 1);

    StackJmp (spu);
}

void StackRet (processor* spu)
{
    assert (spu != NULL);

    stack_errcodes_type errcode = NO_ERR;

    spu->ic = StackPop (&(spu->ret_stack), &errcode);
}
