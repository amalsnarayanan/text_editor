/*
 * PROJECT NAME : TEXT EDITOR
 *
 * DESCRIPTION  : Implementation of dynamically resizable stacks
 *                used for Undo and Redo operations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "edit_history.h"

/* Initial capacity of the stack */
#define INITIAL_CAPACITY 5


/*
 * Function    : initStack
 * Description : Initialize an empty stack.
 *               A top value of -1 indicates that the stack is empty.
 */
void initStack(Stack *stack)
{
    stack->top = -1;
    stack->capacity = INITIAL_CAPACITY;

    stack->operations = malloc(stack->capacity * sizeof(Operation));

    if(stack->operations == NULL)
    {
        stack->capacity = 0;
    }
}


/*
 * Function    : isStackEmpty
 * Description : Check whether the stack contains any operations.
 */
int isStackEmpty(Stack *stack)
{
    return stack->top == -1;
}


/*
 * Function    : push
 * Description : Add an operation to the top of the stack.
 *               If the stack is full, double its capacity before
 *               inserting the new operation.
 */
int push(Stack *stack, Operation operation)
{
    Operation *temp;
    int newCapacity;

    /* Allocate memory if stack initialization failed */
    if(stack->capacity == 0)
    {
        stack->capacity = INITIAL_CAPACITY;

        stack->operations = malloc(stack->capacity * sizeof(Operation));

        if(stack->operations == NULL)
        {
            stack->capacity = 0;
            return 0;
        }
    }

    /* Resize the stack when it becomes full */
    if(stack->top == stack->capacity - 1)
    {
        newCapacity = stack->capacity * 2;

        temp = realloc(stack->operations,
                       newCapacity * sizeof(Operation));

        if(temp == NULL)
        {
            return 0;
        }

        stack->operations = temp;
        stack->capacity = newCapacity;
    }

    /* Insert the operation at the top of the stack */
    stack->top++;
    stack->operations[stack->top] = operation;

    return 1;
}


/*
 * Function    : pop
 * Description : Remove the top operation from the stack.
 *               Copy the removed operation into the variable
 *               provided by the caller.
 */
int pop(Stack *stack, Operation *operation)
{
    /* Check whether the stack is empty */
    if(isStackEmpty(stack))
    {
        return 0;
    }

    *operation = stack->operations[stack->top];

    stack->top--;

    return 1;
}


/*
 * Function    : freeStack
 * Description : Free all memory allocated for the stack,
 *               including the text stored in its operations.
 */
void freeStack(Stack *stack)
{
    int i;

    /* Free text associated with all remaining operations */
    for(i = 0; i <= stack->top; i++)
    {
        free(stack->operations[i].text);
    }

    /* Free the dynamically allocated stack array */
    free(stack->operations);

    stack->operations = NULL;
    stack->top = -1;
    stack->capacity = 0;
}


/*
 * Function    : clearStack
 * Description : Remove all operations currently stored in the stack.
 *               Keep the allocated stack memory for future reuse.
 */
void clearStack(Stack *stack)
{
    int i;

    /* Free text associated with all stored operations */
    for(i = 0; i <= stack->top; i++)
    {
        free(stack->operations[i].text);
    }

    stack->top = -1;
}