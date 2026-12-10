#include "editor.h"

int main()
{
    TextEditor editor;
    int choice;
    char text[1000];

    /* Initialize the text editor */
    initEditor(&editor);

    while(1)
    {
        printf("\n");
        printf("============================================\n");
        printf("              TEXT EDITOR v1.0              \n");
        printf("============================================\n");

        printf("\n");
        printf("              EDITING OPTIONS               \n");
        printf("--------------------------------------------\n");
        printf("  1.  Insert Text\n");
        printf("  2.  Delete Text\n");
        printf("  3.  Move Cursor Up\n");
        printf("  4.  Move Cursor Down\n");
        printf("  5.  Move Cursor Left\n");
        printf("  6.  Move Cursor Right\n");

        printf("\n");
        printf("              HISTORY OPTIONS               \n");
        printf("--------------------------------------------\n");
        printf("  7.  Undo\n");
        printf("  8.  Redo\n");

        printf("\n");
        printf("              OTHER OPTIONS                 \n");
        printf("--------------------------------------------\n");
        printf("  9.  Display Text\n");
        printf(" 10.  Exit Editor\n");

        printf("--------------------------------------------\n");
        printf("\nEnter your choice: ");

        scanf("%d", &choice);
        getchar();

        switch(choice)
        {
            case 1:
            {
                printf("\nEnter the text: ");
                fgets(text, sizeof(text), stdin);

                text[strcspn(text, "\n")] = '\0';

                if(text[0] == '\0')
                {
                    if(insertNewLine(&editor) == SUCCESS)
                        printf("\n[SUCCESS] New line created.\n");
                    else
                        printf("\n[ERROR] Unable to create new line.\n");
                }
                else
                {
                    if(insertText(&editor, text) == SUCCESS)
                        printf("\n[SUCCESS] Text inserted successfully.\n");
                    else
                        printf("\n[ERROR] Text insertion failed.\n");
                }

                break;
            }

            case 2:
            {
                if(deleteText(&editor) == SUCCESS)
                    printf("\n[SUCCESS] Text deleted successfully.\n");
                else
                    printf("\n[INFO] Nothing to delete at the current cursor position.\n");

                break;
            }

            case 3:
            {
                moveCursorUp(&editor);
                printf("[INFO] Cursor moved up.\n");
                break;
            }

            case 4:
            {
                moveCursorDown(&editor);
                printf("[INFO] Cursor moved down.\n");
                break;
            }

            case 5:
            {
                moveCursorLeft(&editor);
                printf("[INFO] Cursor moved left.\n");
                break;
            }

            case 6:
            {
                moveCursorRight(&editor);
                printf("[INFO] Cursor moved right.\n");
                break;
            }

            case 7:
            {
                if(undo(&editor) == SUCCESS)
                    printf("\n[SUCCESS] Undo operation completed.\n");
                else
                    printf("\n[INFO] No previous operation to undo.\n");

                break;
            }

            case 8:
            {
                if(redo(&editor) == SUCCESS)
                    printf("\n[SUCCESS] Redo operation completed.\n");
                else
                    printf("\n[INFO] No operation available to redo.\n");

                break;
            }

            case 9:
            {
                printf("\n--------------- DOCUMENT ----------------\n");
                displayText(&editor);
                printf("-----------------------------------------\n");

                break;
            }

            case 10:
            {
                printf("\nClosing Text Editor...\n");

                freeEditor(&editor);

                printf("[SUCCESS] All resources released.\n");
                printf("Thank you for using Text Editor v1.0!\n\n");

                return 0;
            }

            default:
            {
                printf("\n[ERROR] Invalid choice! Please select 1-10.\n");
                break;
            }
        }
    }

    return 0;
}