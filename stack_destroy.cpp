#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "processor.h"

void ProcessorDestroy (processor* spu)
{
    StackDestroy (&(spu->stack));

    StackDestroy (&(spu->ret_stack));

    free (spu->bytecode.data);
}

stack_errcodes_type StackDestroy (stack_type* stack)
{
    assert (stack != NULL);

    free (stack->data);

    return NO_ERR;
}
