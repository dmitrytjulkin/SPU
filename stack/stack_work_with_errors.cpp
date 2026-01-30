#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <string.h>

#include "../processor/processor.h"

bool IsZero (stack_elem_type a);

stack_errcodes_type StackVerify (stack_type* stack, const char* filename,
                                 const char* funcname, int numstring)
{
    assert (funcname != NULL);
    assert (filename != NULL);

    if (stack == NULL) {
        printf ("Program ended with error code %d\n", STACK_NULL_ERR);
        printf ("Stack pointer = 0\n");

        StackDump (stack, STACK_NULL_ERR, filename, funcname, numstring);

        return STACK_NULL_ERR;
    }

    if (stack->data == NULL) {
        printf ("Program ended with error code %d\n", STACK_DATA_NULL_ERR);
        printf ("Stack data pointer = 0\n");

        StackDump (stack, STACK_DATA_NULL_ERR, filename, funcname, numstring);

        return STACK_DATA_NULL_ERR;
    }

    if (stack->capacity <= 0) {
        printf ("Program ended with error code %d\n", NO_SPACE_ERR);
        printf ("Stack capacity equal 0\n");

        StackDump (stack, NO_SPACE_ERR, filename, funcname, numstring);

        return NO_SPACE_ERR;
        }

    if (stack->size < 0) {
        printf ("Program ended with error code %d\n", ILLEGAL_SIZE);
        printf ("Stack size bigger than stack capacity\n");

        StackDump (stack, ILLEGAL_SIZE, filename, funcname, numstring);

        return ILLEGAL_SIZE;
    }

    if (stack->size > stack->capacity) {
        printf ("Program ended with error code %d\n", OVERFLOWED);
        printf ("Stack size bigger than stack capacity\n");

        StackDump (stack, OVERFLOWED, filename, funcname, numstring);

        return OVERFLOWED;
    }

    if (!IsZero(stack->data[0] - CANARY1) ||
        !IsZero(stack->data[stack->capacity + 1] - CANARY2)) {
        printf ("PASSED PASSED\n");
        printf ("Program ended with error code %d\n", CANARY_DIED);
        printf ("Canary was changed\n");

        StackDump (stack, CANARY_DIED, filename, funcname, numstring);

        return CANARY_DIED;
    }

    for (size_t i = stack->size + 1; i <= stack->capacity; ++i) {
        if (!IsZero(stack->data[i] - POISON)) {
        printf ("Program ended with error code %d\n", POISON_ERROR);
        printf ("Stack's cell wasn't poisoned\n");

        StackDump (stack, POISON_ERROR, filename, funcname, numstring);

        return POISON_ERROR;
        }
    }

    return NO_ERR;
}

stack_errcodes_type StackDump (stack_type* stack, stack_errcodes_type errcode,
                               const char* filename, const char* funcname, int numstring)
{
    assert (filename != NULL);
    assert (funcname != NULL);

    FILE* fp = fopen ("errcode_output.txt", "a");

    if (fp == NULL) {
        printf ("Program ended with error code %d\n", ERR_OPEN_ERR_FILE);
        printf ("Failed to open file for error codes\n");

        return ERR_OPEN_ERR_FILE;
    }

    fprintf (fp, "StackDump called from file %s, from function %s in line %d\n",
             filename, funcname, numstring);
    fprintf (fp, "with error code: %d\n", errcode);

    if (stack != NULL) {
        fprintf (fp, "\nStack size: %zu\n", stack->size);
        fprintf (fp, "Stack capacity: %zu\n", stack->capacity);
        fprintf (fp, "Location of stack [%p]\n", &stack);
        fprintf (fp, "Location of stack data [%p]\n\n", &stack->data);

        fprintf (fp, "Stack data:\n");
        PrintStack (stack, fp);
    }

    fclose (fp);

    return NO_ERR;
}

stack_errcodes_type PrintStack (stack_type* stack, FILE* fp)
{
    assert (stack != NULL);
    assert (fp != NULL);

    stack_errcodes_type errcode = NO_ERR;

    for (size_t i = 1; i <= stack->capacity; ++i) {
        if (IsZero(stack->data[i] - POISON))
            fprintf (fp, "[ ] ");

        else
            fprintf (fp, "[" SPEC "] ", stack->data[i]);
    }

    fprintf (fp, "\n\n");

    return errcode;
}
