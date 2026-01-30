#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "../processor/processor.h"

stack_errcodes_type StackDestroy (stack_type* stack)
{
    assert (stack != NULL);

    free (stack->data);

    return NO_ERR;
}
