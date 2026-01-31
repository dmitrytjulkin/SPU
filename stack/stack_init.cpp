#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "../processor/processor.h"


stack_errcodes_type StackInit (stack_type* stack)
{
    if (stack == NULL) {
        printf ("Program ended with error code %d\n", STACK_NULL_ERR);
        printf ("Stack pointer = 0\n");

        DUMP (STACK_NULL_ERR);

        return STACK_NULL_ERR;
    }

    stack->capacity = CAPACITY_INIT;
    stack->size = 0;

    stack->data = (stack_elem_type*) calloc (stack->capacity + SIZE_FOR_CANARY, sizeof (stack_elem_type));
    assert (stack->data != NULL);

    stack->data[0] = CANARY1;

    for (size_t i = 1; i <= stack->capacity; ++i)
        stack->data[i] = POISON;

    stack->data[stack->capacity + 1] = CANARY2;

    stack_errcodes_type errcode = NO_ERR;

    errcode = StackVerify (stack, __FILE__, __func__, __LINE__);

    return errcode;
}
