/*
 * PROJECT NAME : TEXT EDITOR
 *
 * DESCRIPTION  : Implementation of core text editor operations.
 */

#include "editor.h"


/* Initialize the text editor */
void initEditor(TextEditor *editor)
{
    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;

    /* Set the initial cursor position */
    editor->cursorLine = 1;
    editor->cursorPos = 0;

    /* Initialize undo and redo stacks */
    initStack(&editor->undoStack);
    initStack(&editor->redoStack);
}

/* Free all nodes and release allocated memory */
void freeEditor(TextEditor *editor)
{
    Node *current = editor->head;
    Node *next;

    /* Traverse and free all nodes */
    while(current != NULL)
    {
        next = current->next;

        free(current->data);
        free(current);

        current = next;
    }

    /* Free undo and redo stacks */
    freeStack(&editor->undoStack);
    freeStack(&editor->redoStack);

    /* Reset editor pointers */
    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;
}

/* Insert text at the current cursor position */
Status insertText(TextEditor *editor, const char *text)
{
    Node *newNode;
    Operation operation;

    int textLength;
    int currentLength;
    int newLength;

    char *newData;

    /* Validate the input text */
    if(text == NULL || text[0] == '\0')
    {
        return FAILURE;
    }

    textLength = strlen(text);

    /* Prepare the undo operation */
    operation.type = INSERT;
    operation.text = malloc(textLength + 1);

    if(operation.text == NULL)
    {
        return FAILURE;
    }

    strcpy(operation.text, text);

    operation.line = editor->cursorLine;

    /* Set the insertion position */
    if(editor->head == NULL)
    {
        operation.position = 0;
    }
    else
    {
        operation.position = editor->cursorPos;
    }

    /* CASE 1: Insert text into an empty editor */
    if(editor->head == NULL)
    {
        newNode = malloc(sizeof(Node));

        if(newNode == NULL)
        {
            free(operation.text);
            return FAILURE;
        }

        newNode->data = malloc(textLength + 1);

        if(newNode->data == NULL)
        {
            free(newNode);
            free(operation.text);
            return FAILURE;
        }

        strcpy(newNode->data, text);

        newNode->prev = NULL;
        newNode->next = NULL;

        editor->head = newNode;
        editor->tail = newNode;
        editor->cursor = newNode;

        editor->cursorLine = 1;
        editor->cursorPos = textLength;
    }

    /* CASE 2: Insert text into an existing line */
    else
    {
        currentLength = strlen(editor->cursor->data);
        newLength = currentLength + textLength;

        newData = malloc(newLength + 1);

        if(newData == NULL)
        {
            free(operation.text);
            return FAILURE;
        }

        /* Copy the text before the cursor */
        memcpy(newData, editor->cursor->data, editor->cursorPos);

        /* Insert the new text */
        memcpy(newData + editor->cursorPos, text, textLength);

        /* Copy the remaining text after the inserted text */
        memcpy(newData + editor->cursorPos + textLength,
               editor->cursor->data + editor->cursorPos,
               currentLength - editor->cursorPos);

        newData[newLength] = '\0';

        /* Replace the old line content */
        free(editor->cursor->data);
        editor->cursor->data = newData;

        /* Update cursor position */
        editor->cursorPos += textLength;
    }

    /* Push the operation onto the undo stack */
    if(push(&editor->undoStack, operation) == 0)
    {
        free(operation.text);
        return FAILURE;
    }

    /* Clear redo history after a new editing operation */
    clearStack(&editor->redoStack);

    return SUCCESS;
}

/* Create a new line after the current cursor line */
Status insertNewLine(TextEditor *editor)
{
    Node *newNode;
    Operation operation;

    /* Check whether a current line exists */
    if(editor->cursor == NULL)
    {
        return FAILURE;
    }

    /* Allocate memory for the new node */
    newNode = malloc(sizeof(Node));

    if(newNode == NULL)
    {
        return FAILURE;
    }

    /* Allocate memory for an empty line */
    newNode->data = malloc(1);

    if(newNode->data == NULL)
    {
        free(newNode);
        return FAILURE;
    }

    newNode->data[0] = '\0';

    /* Prepare the undo operation */
    operation.type = NEW_LINE;
    operation.text = NULL;
    operation.line = editor->cursorLine;
    operation.position = editor->cursorPos;

    /* Link the new node with adjacent nodes */
    newNode->prev = editor->cursor;
    newNode->next = editor->cursor->next;

    if(editor->cursor->next != NULL)
    {
        editor->cursor->next->prev = newNode;
    }
    else
    {
        editor->tail = newNode;
    }

    editor->cursor->next = newNode;

    /* Move the cursor to the new line */
    editor->cursor = newNode;
    editor->cursorLine++;
    editor->cursorPos = 0;

    /* Push the operation onto the undo stack */
    if(push(&editor->undoStack, operation) == 0)
    {
        /* Restore the original list if push fails */
        if(newNode->next != NULL)
        {
            newNode->next->prev = newNode->prev;
        }
        else
        {
            editor->tail = newNode->prev;
        }

        newNode->prev->next = newNode->next;

        editor->cursor = newNode->prev;
        editor->cursorLine--;
        editor->cursorPos = operation.position;

        free(newNode->data);
        free(newNode);

        return FAILURE;
    }

    /* Clear redo history after a new operation */
    clearStack(&editor->redoStack);

    return SUCCESS;
}

/* Delete the character at the current cursor position */
Status deleteText(TextEditor *editor)
{
    Operation operation;

    int currentLength;
    int newLength;

    char *newData;

    /* Check whether a current line exists */
    if(editor->cursor == NULL)
    {
        return FAILURE;
    }

    currentLength = strlen(editor->cursor->data);

    /* Check whether the cursor is at the end of the line */
    if(editor->cursorPos >= currentLength)
    {
        return FAILURE;
    }

    /* Prepare the undo operation */
    operation.type = DELETE;
    operation.text = malloc(2);

    if(operation.text == NULL)
    {
        return FAILURE;
    }

    operation.text[0] = editor->cursor->data[editor->cursorPos];
    operation.text[1] = '\0';

    operation.line = editor->cursorLine;
    operation.position = editor->cursorPos;

    newLength = currentLength - 1;

    /* Allocate memory for the updated string */
    newData = malloc(newLength + 1);

    if(newData == NULL)
    {
        free(operation.text);
        return FAILURE;
    }

    /* Copy the characters before the deleted character */
    memcpy(newData, editor->cursor->data, editor->cursorPos);

    /* Copy the remaining characters */
    memcpy(newData + editor->cursorPos,
           editor->cursor->data + editor->cursorPos + 1,
           currentLength - editor->cursorPos);

    newData[newLength] = '\0';

    /* Replace the old string */
    free(editor->cursor->data);
    editor->cursor->data = newData;

    /* Push the delete operation onto the undo stack */
    if(push(&editor->undoStack, operation) == 0)
    {
        free(operation.text);
        return FAILURE;
    }

    /* Clear redo history after a new operation */
    clearStack(&editor->redoStack);

    return SUCCESS;
}

/* Undo the most recent editing operation */
Status undo(TextEditor *editor)
{
    Operation operation;
    Node *current;

    int targetLine;
    int length;
    int textLength;
    int newLength;

    char *newData;

    /* Check whether an undo operation is available */
    if(isStackEmpty(&editor->undoStack))
    {
        return FAILURE;
    }

    /* Retrieve the most recent operation */
    pop(&editor->undoStack, &operation);

    /* Locate the line where the operation occurred */
    targetLine = operation.line;
    current = editor->head;

    while(current != NULL && targetLine > 1)
    {
        current = current->next;
        targetLine--;
    }

    if(current == NULL)
    {
        return FAILURE;
    }

    /* CASE 1: Undo an INSERT operation */
    if(operation.type == INSERT)
    {
        length = strlen(current->data);
        textLength = strlen(operation.text);

        newLength = length - textLength;
        newData = malloc(newLength + 1);

        if(newData == NULL)
        {
            return FAILURE;
        }

        /* Copy the text before the inserted content */
        memcpy(newData, current->data, operation.position);

        /* Copy the remaining text */
        memcpy(newData + operation.position,
               current->data + operation.position + textLength,
               length - operation.position - textLength);

        newData[newLength] = '\0';

        free(current->data);
        current->data = newData;

        /* Restore the cursor position */
        editor->cursor = current;
        editor->cursorLine = operation.line;
        editor->cursorPos = operation.position;
    }

    /* CASE 2: Undo a DELETE operation */
    else if(operation.type == DELETE)
    {
        length = strlen(current->data);
        textLength = strlen(operation.text);

        newLength = length + textLength;
        newData = malloc(newLength + 1);

        if(newData == NULL)
        {
            return FAILURE;
        }

        /* Copy the text before the deleted content */
        memcpy(newData, current->data, operation.position);

        /* Restore the deleted text */
        memcpy(newData + operation.position,
               operation.text, textLength);

        /* Copy the remaining text */
        memcpy(newData + operation.position + textLength,
               current->data + operation.position,
               length - operation.position);

        newData[newLength] = '\0';

        free(current->data);
        current->data = newData;

        /* Restore the cursor position */
        editor->cursor = current;
        editor->cursorLine = operation.line;
        editor->cursorPos = operation.position;
    }

    /* CASE 3: Undo a NEW_LINE operation */
    else if(operation.type == NEW_LINE)
    {
        Node *lineToDelete = current->next;

        /* Check whether the newly created line exists */
        if(lineToDelete == NULL)
        {
            return FAILURE;
        }

        /* Reconnect the adjacent lines */
        current->next = lineToDelete->next;

        if(lineToDelete->next != NULL)
        {
            lineToDelete->next->prev = current;
        }
        else
        {
            editor->tail = current;
        }

        /* Restore the cursor position */
        editor->cursor = current;
        editor->cursorLine = operation.line;
        editor->cursorPos = operation.position;

        free(lineToDelete->data);
        free(lineToDelete);
    }

    /* Move the operation to the redo stack */
    if(push(&editor->redoStack, operation) == 0)
    {
        free(operation.text);
        return FAILURE;
    }

    return SUCCESS;
}

/*
 * Redo the most recently undone operation.
 *
 * INSERT operation   : Insert the text again.
 * DELETE operation   : Delete the text again.
 * NEW_LINE operation: Recreate the new line.
 *
 * The operation is moved from the Redo stack back to the Undo stack.
 */
Status redo(TextEditor *editor)
{
    Operation operation;
    Node *current;

    int targetLine;
    int length;
    int textLength;
    int newLength;

    char *newData;

    /* Check whether an operation is available for Redo */
    if(isStackEmpty(&editor->redoStack))
    {
        return FAILURE;
    }

    /* Get the most recently undone operation */
    pop(&editor->redoStack, &operation);

    /* Find the line where the operation occurred */
    targetLine = operation.line;
    current = editor->head;

    while(current != NULL && targetLine > 1)
    {
        current = current->next;
        targetLine--;
    }

    if(current == NULL)
    {
        return FAILURE;
    }

    /* CASE 1: Redo an INSERT operation */
    if(operation.type == INSERT)
    {
        length = strlen(current->data);
        textLength = strlen(operation.text);

        newLength = length + textLength;

        newData = malloc(newLength + 1);

        if(newData == NULL)
        {
            return FAILURE;
        }

        /* Copy text before the insertion position */
        memcpy(newData, current->data, operation.position);

        /* Insert the text again */
        memcpy(newData + operation.position, operation.text, textLength);

        /* Copy the remaining text */
        memcpy(newData + operation.position + textLength,
               current->data + operation.position,
               length - operation.position);

        newData[newLength] = '\0';

        free(current->data);
        current->data = newData;

        /* Restore the cursor position after the inserted text */
        editor->cursor = current;
        editor->cursorLine = operation.line;
        editor->cursorPos = operation.position + textLength;
    }

    /* CASE 2: Redo a DELETE operation */
    else if(operation.type == DELETE)
    {
        length = strlen(current->data);
        textLength = strlen(operation.text);

        newLength = length - textLength;

        newData = malloc(newLength + 1);

        if(newData == NULL)
        {
            return FAILURE;
        }

        /* Copy text before the deleted text */
        memcpy(newData, current->data, operation.position);

        /* Copy text after the deleted text */
        memcpy(newData + operation.position,
               current->data + operation.position + textLength,
               length - operation.position - textLength);

        newData[newLength] = '\0';

        free(current->data);
        current->data = newData;

        /* Keep the cursor at the deletion position */
        editor->cursor = current;
        editor->cursorLine = operation.line;
        editor->cursorPos = operation.position;
    }

    /* CASE 3: Redo a NEW_LINE operation */
    else if(operation.type == NEW_LINE)
    {
        Node *newNode;

        /* Allocate memory for the new line */
        newNode = malloc(sizeof(Node));

        if(newNode == NULL)
        {
            return FAILURE;
        }

        newNode->data = malloc(1);

        if(newNode->data == NULL)
        {
            free(newNode);
            return FAILURE;
        }

        newNode->data[0] = '\0';

        /* Insert the new node after the current line */
        newNode->prev = current;
        newNode->next = current->next;

        if(current->next != NULL)
        {
            current->next->prev = newNode;
        }
        else
        {
            editor->tail = newNode;
        }

        current->next = newNode;

        /* Move the cursor to the newly recreated line */
        editor->cursor = newNode;
        editor->cursorLine = operation.line + 1;
        editor->cursorPos = 0;
    }

    /* Move the operation back to the Undo stack */
    /* The text pointer is transferred to the Undo stack */
    if(push(&editor->undoStack, operation) == 0)
    {
        free(operation.text);
        return FAILURE;
    }

    return SUCCESS;
}

/*
 * Display all the text stored in the editor.
 * Each node of the doubly linked list represents one line of text.
 */
void displayText(TextEditor *editor)
{
    Node *current;
    int lineNumber = 1;

    /* Check whether the editor contains any text */
    if(editor->head == NULL)
    {
        printf("\nEditor is empty\n");
        return;
    }

    printf("\n================ Text ================\n");

    current = editor->head;

    /* Traverse the linked list from the first line to the last line */
    while(current != NULL)
    {
        printf("%d. %s\n", lineNumber, current->data);

        current = current->next;
        lineNumber++;
    }

    printf("=======================================\n");

    /* Display the current cursor position */
    printf("Cursor: Line %d, Position %d\n",
           editor->cursorLine, editor->cursorPos);
}

/*
 * Move the cursor one position to the left.
 * The cursor cannot move before the beginning of the current line.
 */
void moveCursorLeft(TextEditor *editor)
{
    /* Do nothing if the editor is empty */
    if(editor->cursor == NULL)
    {
        return;
    }

    /* Move left if the cursor is not at the beginning of the line */
    if(editor->cursorPos > 0)
    {
        editor->cursorPos--;
    }
}

/*
 * Move the cursor one position to the right.
 * The cursor cannot move beyond the end of the current line.
 */
void moveCursorRight(TextEditor *editor)
{
    int length;

    /* Do nothing if the editor is empty */
    if(editor->cursor == NULL)
    {
        return;
    }

    length = strlen(editor->cursor->data);

    /* Move right if the cursor is not at the end of the line */
    if(editor->cursorPos < length)
    {
        editor->cursorPos++;
    }
}

/*
 * Move the cursor to the previous line.
 * If the previous line is shorter than the current cursor position,
 * place the cursor at its end.
 */
void moveCursorUp(TextEditor *editor)
{
    int length;

    /* Do nothing if the editor is empty */
    if(editor->cursor == NULL)
    {
        return;
    }

    /* Check whether a previous line exists */
    if(editor->cursor->prev != NULL)
    {
        editor->cursor = editor->cursor->prev;
        editor->cursorLine--;

        length = strlen(editor->cursor->data);

        /* Keep the cursor within the length of the new line */
        if(editor->cursorPos > length)
        {
            editor->cursorPos = length;
        }
    }
}

/*
 * Move the cursor to the next line.
 * If the next line is shorter than the current cursor position,
 * place the cursor at its end.
 */
void moveCursorDown(TextEditor *editor)
{
    int length;

    /* Do nothing if the editor is empty */
    if(editor->cursor == NULL)
    {
        return;
    }

    /* Check whether a next line exists */
    if(editor->cursor->next != NULL)
    {
        editor->cursor = editor->cursor->next;
        editor->cursorLine++;

        length = strlen(editor->cursor->data);

        /* Keep the cursor within the length of the new line */
        if(editor->cursorPos > length)
        {
            editor->cursorPos = length;
        }
    }
}