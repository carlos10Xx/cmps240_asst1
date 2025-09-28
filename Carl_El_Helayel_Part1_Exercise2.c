#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct pcb
{
    int pid;          
    char name[50];    
    struct pcb *next; 
    struct pcb *prev; 
};
void addProcess(struct pcb **list, int pid, char name[]);
void removeProcess(struct pcb **list, int pid);
void displayList(struct pcb *list);
struct pcb *searchProcess(struct pcb *list, int pid);
void clearList(struct pcb **list);
void displayMenu();
int main()
{
    struct pcb *list = NULL;
    int choice, pid;
    char name[50];
    struct pcb *found;
    printf("Available Options:\n");
    while (1)
    {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter PID: ");
            scanf("%d", &pid);
            printf("Enter Name: ");
            scanf("%s", name);
            addProcess(&list, pid, name);
            break;
        case 2:
            if (list == NULL)
            {
                printf("Ready queue is empty!\n");
            }
            else
            {
                printf("Enter PID to remove: ");
                scanf("%d", &pid);
                removeProcess(&list, pid);
            }
            break;
        case 3:
            displayList(list);
            break;
        case 4:
            if (list == NULL)
            {
                printf("Ready queue is empty!\n");
            }
            else
            {
                printf("Enter PID to search: ");
                scanf("%d", &pid);
                found = searchProcess(list, pid);
                if (found != NULL)
                {
                    printf("Process found -> Name: %s\n", found->name);
                }
                else
                {
                    printf("Process with PID %d not found!\n", pid);
                }
            }
            break;
        case 5:
            printf("Freeing all PCBs and exiting...\n");
            clearList(&list);
            return 0;

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
void displayMenu()
{
    printf("\n1. Add Process\n");
    printf("2. Remove Process by PID\n");
    printf("3. Display Ready Queue\n");
    printf("4. Search Process\n");
    printf("5. Exit\n");
}
void addProcess(struct pcb **list, int pid, char name[])
{
    if (searchProcess(*list, pid) != NULL)
    {
        printf("Error: Process with PID %d already exists!\n", pid);
        return;
    }
    struct pcb *newPCB = (struct pcb *)malloc(sizeof(struct pcb));
    if (newPCB == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    newPCB->pid = pid;
    strcpy(newPCB->name, name);
    if (*list == NULL)
    {
        newPCB->next = newPCB;
        newPCB->prev = newPCB;
        *list = newPCB;
    }
    else
    {
        struct pcb *last = (*list)->prev;
        newPCB->next = *list;
        newPCB->prev = last;
        last->next = newPCB;
        (*list)->prev = newPCB;
    }
    printf("Process added successfully.\n");
}
void removeProcess(struct pcb **list, int pid)
{
    if (*list == NULL)
    {
        printf("Ready queue is empty!\n");
        return;
    }
    struct pcb *current = *list;
    struct pcb *toDelete = NULL;
    do
    {
        if (current->pid == pid)
        {
            toDelete = current;
            break;
        }
        current = current->next;
    } while (current != *list);

    if (toDelete == NULL)
    {
        printf("Process with PID %d not found!\n", pid);
        return;
    }
    if (toDelete->next == toDelete && toDelete->prev == toDelete)
    {
        *list = NULL;
    }
    else
    {
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        if (toDelete == *list)
        {
            *list = toDelete->next;
        }
    }
    printf("Process with PID %d removed.\n", toDelete->pid);
    free(toDelete);
}
void displayList(struct pcb *list)
{
    if (list == NULL)
    {
        printf("Ready queue is empty.\n");
        return;
    }
    printf("Current Processes:\n");
    struct pcb *current = list;
    do
    {
        printf("PID: %d, Name: %s\n", current->pid, current->name);
        current = current->next;
    } while (current != list);
}
struct pcb *searchProcess(struct pcb *list, int pid)
{
    if (list == NULL)
    {
        return NULL;
    }
    struct pcb *current = list;
    do
    {
        if (current->pid == pid)
        {
            return current;
        }
        current = current->next;
    } while (current != list);

    return NULL;
}
void clearList(struct pcb **list)
{
    if (*list == NULL)
    {
        return;
    }
    struct pcb *current = *list;
    struct pcb *next;
    (*list)->prev->next = NULL;

    while (current != NULL)
    {
        next = current->next;
        free(current);
        current = next;
    }
}