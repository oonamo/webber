#ifndef _STACK_H
#define _STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct simp_stack_item
{
    void *value;
    struct simp_stack_item *prev;
} simp_stack_item;

typedef struct
{
    simp_stack_item *head;
    size_t len;
} simp_stack;

bool simp_stack_push(simp_stack *stack, void *item);
bool simp_stack_pop(simp_stack *stack, void **pop_item);
size_t simp_stack_len(simp_stack *stack);

#ifdef simp_DEBUG
void simp_stack_print(simp_stack* stack);
#endif

#endif
