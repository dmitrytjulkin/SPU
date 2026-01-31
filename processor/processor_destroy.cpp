#include <stdio.h>
#include <assert.h>

#include "processor.h"

void ProcessorDestroy (processor* spu)
{
    assert (spu != NULL);

    StackDestroy (&(spu->stack));

    StackDestroy (&(spu->ret_stack));

    free (spu->bytecode.data);
}
