#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char usn[20];
    char name[30];
    int sem;
    char dept[20];
    struct Node *next;
};

struct Node *start = NULL;

// Create a new student node
struct Node* create()
{
    struct Node *p;

    p = (struct Node*)malloc(sizeof(struct Node));

    printf("Enter USN: ");
    scanf("%s", p->usn);

    printf("Enter Name: ");
    scanf("%s", p->name);

    printf("Enter Semester: ");
    scanf("%d", &p->sem);

    printf("Enter Department: ");
    scanf("%s", p->dept);

    p->next = NULL;

    return p;
}

// Insert student at end
void insertEnd()
{
    struct Node *p, *q;

    p = create();

    if (start == NULL)
        start = p;
    else
    {
        q = start;

        while (q->next != NULL)
            q = q->next;

        q->next = p;
    }
}

// Display all students
void display()
{
    struct Node *q = start;

    if (start == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("\nUSN\tName\tSem\tDepartment\n");

    while (q != NULL)
    {
        printf("%s\t%s\t%d\t%s\n",
               q->usn, q->name, q->sem, q->dept);

        q = q->next;
    }
}

// Display students of a given semester
void displaySemester()
{
    struct Node *q = start;
    int sem;

    printf("Enter semester: ");
    scanf("%d", &sem);

    while (q != NULL)
    {
        if (q->sem == sem)
            printf("%s\t%s\t%d\t%s\n",
                   q->usn, q->name, q->sem, q->dept);

        q = q->next;
    }
}

// Insert a student after a given name
void insertAfter()
{
    struct Node *q, *p;
    char name[30];

    printf("Enter name after which to insert: ");
    scanf("%s", name);

    q = start;

    while (q != NULL)
    {
        if (strcmp(q->name, name) == 0)
        {
            p = create();

            p->next = q->next;
            q->next = p;

            printf("Student inserted successfully\n");
            return;
        }

        q = q->next;
    }

    printf("Student not found\n");
}

// Delete student using USN
void deleteStudent()
{
    struct Node *q, *p;
    char usn[20];

    printf("Enter USN to delete: ");
    scanf("%s", usn);

    q = start;
    p = NULL;

    while (q != NULL)
    {
        if (strcmp(q->usn, usn) == 0)
        {
            if (p == NULL)
                start = q->next;
            else
                p->next = q->next;

            free(q);

            printf("Student deleted successfully\n");
            return;
        }

        p = q;
        q = q->next;
    }

    printf("Student not found\n");
}

int main()
{
    int choice, n, i;

    while (1)
    {
        printf("\n--- STUDENT RECORD MENU ---\n");
        printf("1. Create Student List\n");
        printf("2. Display All Students\n");
        printf("3. Display Students by Semester\n");
        printf("4. Insert After Name\n");
        printf("5. Delete Student by USN\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter number of students: ");
                scanf("%d", &n);

                for (i = 0; i < n; i++)
                    insertEnd();

                printf("List created successfully\n");
                break;

            case 2:
                display();
                break;

            case 3:
                displaySemester();
                break;

            case 4:
                insertAfter();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
