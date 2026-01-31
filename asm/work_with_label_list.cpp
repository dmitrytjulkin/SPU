#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "asm.h"

void InitLabelList (label_list_t* label_list)
{
    assert (label_list != NULL);

    label_list->capacity = INITIAL_CAPACITY;

    label_list->data = (int *) calloc (label_list->capacity, sizeof(int));
    assert (label_list != NULL);
}

void ResizeLabelList (label_list_t* label_list)
{
    assert (label_list != NULL);

    label_list->capacity *= 2;

    label_list->data = (int*) realloc (label_list->data, label_list->capacity * sizeof(int));
    assert (label_list != NULL);
}

void DestroyLabelList (label_list_t* label_list)
{
    assert (label_list != NULL);

    free (label_list->data);
}

