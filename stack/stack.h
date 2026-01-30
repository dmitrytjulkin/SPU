#pragma once

#include "../processor/processor.h"

typedef int stack_elem_type;
#define SPEC "%d"

const stack_elem_type CANARY1 = (stack_elem_type) 0xEDA0DEDA;
const stack_elem_type CANARY2 = (stack_elem_type) 0xBABEBABE;
const stack_elem_type POISON = (stack_elem_type) 0xB011B011;

const int CAPACITY_INIT = 5;
const int EXTRA_SIZE = 10;
const int SIZE_FOR_CANARY = 2;

struct stack_type {
        size_t size;
        size_t capacity;
        stack_elem_type* data;
};

enum stack_errcodes_type {
        NO_ERR,
        STACK_NULL_ERR,
        STACK_DATA_NULL_ERR,
        NO_SPACE_ERR,
        ILLEGAL_SIZE,
        INCORRECT_INPUT,
        INCORRECT_INPUT_ARG,
        OVERFLOWED,
        CANARY_DIED,
        CANARY_IN_DANGER,
        ERR_OPEN_INPUT_FILE,
        ERR_OPEN_ERR_FILE,
        POISON_ERROR,
        DIVISION_BY_ZERO
};

stack_errcodes_type StackInit    (stack_type* stack);

stack_errcodes_type StackResize  (stack_type* stack);
stack_errcodes_type StackPush    (stack_type* stack, stack_elem_type value);
stack_elem_type     StackPop     (stack_type* stack, stack_errcodes_type* errcode);

stack_errcodes_type StackDestroy (stack_type* stack);

stack_errcodes_type StackVerify (stack_type* stack,
                                 const char* filename, const char* funcname, int num_string);
stack_errcodes_type StackDump   (stack_type* stack, stack_errcodes_type errcode,
                                 const char* filename, const char* funcname, int num_string);
stack_errcodes_type PrintStack  (stack_type* stack, FILE* fp);

#define RETURN_IF_ERR if (errcode != NO_ERR) return errcode

#define PRE_VERIFY                                                                      \
        stack_errcodes_type errcode = NO_ERR;                                           \
                                                                                        \
        if ((errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)    \
                return errcode;                                                         \


#define POST_VERIFY                                                                     \
        if (errcode != NO_ERR &&                                                        \
            (errcode = StackVerify (stack, __FILE__, __func__, __LINE__)) != NO_ERR)    \
                return errcode;                                                         \

#define DUMP(errcode) StackDump (stack, errcode, __FILE__, __func__, __LINE__)
