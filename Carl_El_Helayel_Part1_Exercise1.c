#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Process
{
    int pid;
    char name[50];
    int burstTime;
    int priority;
    struct Process *next;
};

void addProcess(struct Process **head);
void ps(struct Process *head);
void simulateScheduler(struct Process *head);
void freeList(struct Process **head);
int main()
{
    struct Process *head = NULL;
    int choice;
    do
    {
        printf("\nMenu:\n");
        printf("1. Add a new process\n");
        printf("2. View the process list\n");
        printf("3. Simulate Priority Scheduling\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addProcess(&head);
            break;
        case 2:
            ps(head);
            break;
        case 3:
            simulateScheduler(head);
            break;
        case 4:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    freeList(&head);
    return 0;
}
void freeList(struct Process **head)
{
    struct Process *current = *head;
    struct Process *next;

    while (current != NULL)
    {
        next = current->next;
        free(current);
        current = next;
    }
}
void addProcess(struct Process **head)
{
    struct Process *newProcess = (struct Process *)malloc(sizeof(struct Process));
    if (newProcess == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    printf("\nEnter process details:\n");
    printf("PID: ");
    scanf("%d", &newProcess->pid);
    struct Process *current = *head;
    while (current != NULL)
    {
        if (current->pid == newProcess->pid)
        {
            printf("Error: Process with PID %d already exists!\n", newProcess->pid);
            free(newProcess);
            return;
        }
        current = current->next;
    }
    printf("Name: ");
    scanf("%s", newProcess->name);
    printf("Burst Time (ms): ");
    scanf("%d", &newProcess->burstTime);
    printf("Priority (smaller number = higher priority): ");
    scanf("%d", &newProcess->priority);
    newProcess->next = NULL;
    if (*head == NULL)
    {
        *head = newProcess;
    }
    else
    {
        struct Process *temp = *head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newProcess;
    }
    printf("Process added successfully.\n");
}
void simulateScheduler(struct Process *head)
{
    if (head == NULL)
    {
        printf("No processes to schedule.\n");
        return;
    }
    struct Process *sortedHead = NULL;
    struct Process *current = head;
    while (current != NULL)
    {
        struct Process *newNode = (struct Process *)malloc(sizeof(struct Process));
        if (newNode == NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }
        newNode->pid = current->pid;
        strcpy(newNode->name, current->name);
        newNode->burstTime = current->burstTime;
        newNode->priority = current->priority;
        newNode->next = NULL;
        if (sortedHead == NULL)
        {
            sortedHead = newNode;
        }
        else
        {
            struct Process *temp = sortedHead;
            struct Process *prev = NULL;

            while (temp != NULL && temp->priority <= newNode->priority)
            {
                prev = temp;
                temp = temp->next;
            }

            if (prev == NULL)
            {
                newNode->next = sortedHead;
                sortedHead = newNode;
            }
            else
            {
                newNode->next = prev->next;
                prev->next = newNode;
            }
        }

        current = current->next;
    }
    printf("\n=== Scheduling Simulation ===\n");
    printf("Execution Order:\n");
    printf("PID\tName\tBurst Time\tPriority\n");
    printf("---\t----\t----------\t--------\n"); // same number of char as the lines
    int currentTime = 0;
    struct Process *temp = sortedHead;

    while (temp != NULL)
    {
        printf("%d\t%s\t%d ms\t\t%d\n",
               temp->pid, temp->name, temp->burstTime, temp->priority);
        printf("  -> Executing from time %d ms to %d ms\n",
               currentTime, currentTime + temp->burstTime);
        currentTime += temp->burstTime;
        temp = temp->next;
    }

    printf("\nTotal execution time: %d ms\n", currentTime);
}

void ps(struct Process *head)
{
    if (head == NULL)
    {
        printf("No processes in the list.\n");
        return;
    }
    printf("\nProcess List:\n");
    printf("PID\tName\tBurst Time\tPriority\n");
    printf("---\t----\t----------\t--------\n"); // same lines as text above

    struct Process *current = head;
    while (current != NULL)
    {
        printf("%d\t%s\t%d ms\t\t%d\n",
               current->pid, current->name, current->burstTime, current->priority);
        current = current->next;
    }
}