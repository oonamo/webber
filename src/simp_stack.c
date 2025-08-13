#include "simp_stack.h"
#include <stdlib.h>

static simp_stack_item *_simp_stack_item_new(void *value)
{
    simp_stack_item *new_item = malloc(sizeof(simp_stack_item));

    new_item->value = value;
    new_item->prev = NULL;

    return new_item;
}

bool simp_stack_push(simp_stack *stack, void *item)
{
    simp_stack_item *new_item = _simp_stack_item_new(item);
    simp_stack_item *current_head = stack->head;

    new_item->prev = current_head;
    stack->head = new_item;

    stack->len++;

    return true;
}

bool simp_stack_pop(simp_stack *stack, void **pop_item)
{
    if (pop_item == NULL || stack->head == NULL)
    {
        return false;
    }

    simp_stack_item *prev = stack->head->prev;
    *pop_item = stack->head->value;

    free(stack->head);

    stack->head = prev;
    stack->len--;

    return true;
}

size_t simp_stack_len(simp_stack *stack) { return stack->len; }
