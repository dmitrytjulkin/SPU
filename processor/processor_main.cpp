#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "processor.h"

stack_errcodes_type ExecuteCommands (processor* spu);

int main ()
{
    processor spu = {};

    ProcessorInit (&spu);
    printf (GREEN "passed initializing\n" COLOR_RESET);

    ExecuteCommands (&spu);
    printf (GREEN "passed executing comands\n" COLOR_RESET);

    ProcessorDestroy (&spu);
    printf (GREEN "passed destroying processor\n" COLOR_RESET);

    return 0;
}

bool IsZero (stack_elem_type a)
{
    if (fabs(a) < 1e-4)
        return 1;

    return 0;
}

stack_errcodes_type ExecuteCommands (processor* spu)
{
    stack_errcodes_type errcode = NO_ERR;

    if ((errcode = StackVerify (&(spu->stack), __FILE__, __func__, __LINE__)) != NO_ERR)
        return errcode;

    int cmd_code = spu->bytecode.data[spu->pc];

    while (cmd_code != HLT) {
        cmd_code = spu->bytecode.data[spu->pc];

        // PrintStack (&(spu->stack), stdout);
        // printf ("cmd = %d\n", cmd_code);

        ++spu->pc;

        switch (cmd_code) {
        case HLT:
            return NO_ERR;

        case PUSH:
            errcode = StackPush (&(spu->stack), spu->bytecode.data[spu->pc]);

            ++spu->pc;

            RETURN_IF_ERR;
            break;

        case ADD:
            errcode = StackAdd (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case SUB:
            errcode = StackSub (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case MUL:
            errcode = StackMul (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case DIV:
            errcode = StackDiv (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case SQRT:
            errcode = StackSqrt (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case IN:
            errcode = StackIn (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case OUT:
            errcode = StackOut (&(spu->stack));

            RETURN_IF_ERR;
            break;

        case JMP:
            StackJmp (spu);
            break;

        case JB:
            StackJb (spu);
            break;

        case JBE:
            StackJbe (spu);
            break;

        case JE:
            StackJe (spu);
            break;

        case JNE:
            StackJne (spu);
            break;

        case JAE:
            StackJae (spu);
            break;

        case JA:
            StackJa (spu);
            break;

        case PUSHR:
            StackPushr (spu);
            break;

        case POPR:
            StackPopr (spu);
            break;

        case CALL:
            StackCall (spu);
            break;

        case RET:
            StackRet (spu);
            break;

        case PUSHM:
            StackPushm (spu);
            break;

        case POPM:
            StackPopm (spu);
            break;

        default:
            StackDump (&(spu->stack), INCORRECT_INPUT, __FILE__, __func__, __LINE__);
            printf ("Program ended with error code %d\n", INCORRECT_INPUT);
            printf ("Incorrect type of comand for stack\n");
            return INCORRECT_INPUT;
        }
    }

    return NO_ERR;
}
