#ifndef EDIT_HISTORY_H
#define EDIT_HISTORY_H

/* Type of editing operation performed by the user */
typedef enum
{
    INSERT,
    NEW_LINE,
    DELETE
} OperationType;

/*
 * Stores information about one editing operation.
 *
 * type     : Type of operation (INSERT, NEW_LINE, or DELETE)
 * text     : Text affected by the operation
 * line     : Line number where the operation occurred
 * position : Cursor position where the operation occurred
 */
typedef struct
{
    OperationType type;
    char *text;

    int line;
    int position;

} Operation;

/*
 * Dynamically resizable stack used for Undo and Redo operations.
 *
 * operations : Dynamically allocated array of operations
 * top        : Index of the top operation
 * capacity   : Current capacity of the allocated array
 */
typedef struct
{
    Operation *operations;

    int top;
    int capacity;

} Stack;

/* Stack initialization and memory cleanup */
void initStack(Stack *stack);
void freeStack(Stack *stack);

/* Stack operations */
int push(Stack *stack, Operation operation);
int pop(Stack *stack, Operation *operation);
int isStackEmpty(Stack *stack);
void clearStack(Stack *stack);

#endif