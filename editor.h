#ifndef EDITOR_H
#define EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "edit_history.h"

/* Return status for editor operations */
typedef enum
{
    FAILURE,
    SUCCESS
} Status;


/* Doubly linked list node representing a line of text */
typedef struct Node
{
    char *data;
    struct Node *prev;
    struct Node *next;

} Node;


/* Main text editor structure */
typedef struct
{
    Node *head;
    Node *tail;
    Node *cursor;

    int cursorLine;
    int cursorPos;

    /* Undo and redo stacks */
    Stack undoStack;
    Stack redoStack;

} TextEditor;


/* Editor initialization and cleanup */
void initEditor(TextEditor *editor);
void freeEditor(TextEditor *editor);


/* Text editing operations */
Status insertText(TextEditor *editor, const char *text);
Status deleteText(TextEditor *editor);
Status insertNewLine(TextEditor *editor);


/* Cursor navigation operations */
void moveCursorUp(TextEditor *editor);
void moveCursorDown(TextEditor *editor);
void moveCursorLeft(TextEditor *editor);
void moveCursorRight(TextEditor *editor);


/* Display operation */
void displayText(TextEditor *editor);


/* Undo and redo operations */
Status undo(TextEditor *editor);
Status redo(TextEditor *editor);

#endif