#include <stdio.h>
#include <assert.h>

#include "../processor/processor.h"



stack_errcodes_type StackResize (stack_type* stack) {
    PRE_VERIFY;

    stack->capacity += EXTRA_SIZE;

    stack->data = (stack_elem_type*) realloc (stack->data, (stack->capacity + SIZE_FOR_CANARY) * sizeof(stack_elem_type));
    assert (stack->data != NULL);

    for (size_t i = stack->size + 1; i <= stack->capacity; ++i)
        stack->data[i] = POISON;

    stack->data[stack->capacity + 1] = CANARY2;

    POST_VERIFY;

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
        printf ("Program ended with error code %d\n", CANARY_IN_DANGER);
        printf ("Canary is about to be changed\n");

        DUMP (CANARY_IN_DANGER);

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
