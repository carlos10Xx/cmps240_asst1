#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <limits.h>

#define MAX_PROCESSES 256
struct ProcessInfo
{
    char name[50];
    int memory;
};
void processC1();
void processC2();
int findMaxInQuarter(struct ProcessInfo processes[], int start, int end);
int main()
{
    pid_t c1_pid, c2_pid;
    printf("Main Process P: PID = %d, PPID = %d\n", getpid(), getppid());
    c1_pid = fork();
    if (c1_pid == 0)
    {
        processC1();
        exit(0);
    }
    c2_pid = fork();
    if (c2_pid == 0)
    {
        processC2();
        exit(0);
    }
    waitpid(c1_pid, NULL, 0);
    waitpid(c2_pid, NULL, 0);

    printf("Main Process P: All child processes completed. Exiting.\n");
    return 0;
}

void processC2()
{
    printf("Process C2: PID = %d, PPID = %d\n", getpid(), getppid());
}

void processC1()
{
    int n, i;
    struct ProcessInfo processes[MAX_PROCESSES];
    pid_t c11_pid, c12_pid, c13_pid, c14_pid;
    int status;
    int quarter_size, start_index, end_index;
    int max_indices[4];
    printf("Process C1: PID = %d, PPID = %d\n", getpid(), getppid());
    printf("Enter the number of processes (max %d): ", MAX_PROCESSES);
    scanf("%d", &n);
    if (n <= 0 || n > MAX_PROCESSES)
    {
        printf("Invalid number of processes. Must be between 1 and %d.\n", MAX_PROCESSES);
        exit(1);
    }
    for (i = 0; i < n; i++)
    {
        printf("Enter name and memory usage (MB) for process %d: ", i + 1);
        scanf("%s %d", processes[i].name, &processes[i].memory);
    }
    printf("\nEntered processes:\n");
    for (i = 0; i < n; i++)
    {
        printf("Process %d: Name = %s, Memory = %d MB\n",
               i + 1, processes[i].name, processes[i].memory);
    }
    printf("\n");
    quarter_size = n / 4;
    if (n % 4 != 0)
    {
        quarter_size++;
    }
    for (i = 0; i < 4; i++)
    {
        start_index = i * quarter_size;
        end_index = (i + 1) * quarter_size - 1;
        if (end_index >= n)
        {
            end_index = n - 1;
        }
        if (start_index >= n)
        {
            max_indices[i] = -1;
            continue;
        }
        pid_t child_pid = fork();
        if (child_pid == 0)
        {
            int max_index = findMaxInQuarter(processes, start_index, end_index);
            printf("Process C1%d: Quarter %d (%d-%d), Max memory at index %d (%s: %d MB)\n",
                   i + 1, i + 1, start_index, end_index, max_index,
                   processes[max_index].name, processes[max_index].memory);
            exit(max_index);
        }
        else
        {
            switch (i)
            {
            case 0:
                c11_pid = child_pid;
                break;
            case 1:
                c12_pid = child_pid;
                break;
            case 2:
                c13_pid = child_pid;
                break;
            case 3:
                c14_pid = child_pid;
                break;
            }
        }
    }
    waitpid(c11_pid, &status, 0);
    if (WIFEXITED(status))
    {
        max_indices[0] = WEXITSTATUS(status);
    }
    waitpid(c12_pid, &status, 0);
    if (WIFEXITED(status))
    {
        max_indices[1] = WEXITSTATUS(status);
    }
    waitpid(c13_pid, &status, 0);
    if (WIFEXITED(status))
    {
        max_indices[2] = WEXITSTATUS(status);
    }
    waitpid(c14_pid, &status, 0);
    if (WIFEXITED(status))
    {
        max_indices[3] = WEXITSTATUS(status);
    }
    int overall_max_index = -1;
    int overall_max_memory = -1;
    for (i = 0; i < 4; i++)
    {
        if (max_indices[i] != -1)
        {
            if (processes[max_indices[i]].memory > overall_max_memory)
            {
                overall_max_memory = processes[max_indices[i]].memory;
                overall_max_index = max_indices[i];
            }
        }
    }
    if (overall_max_index != -1)
    {
        printf("Process with highest memory usage:\n");
        printf("Index: %d, Name: %s, Memory: %d MB\n",
               overall_max_index, processes[overall_max_index].name,
               processes[overall_max_index].memory);
    }
    else
    {
        printf("No processes found.\n");
    }
}
int findMaxInQuarter(struct ProcessInfo processes[], int start, int end)
{
    int max_index = start;
    int max_memory = processes[start].memory;

    for (int i = start + 1; i <= end; i++)
    {
        if (processes[i].memory > max_memory)
        {
            max_memory = processes[i].memory;
            max_index = i;
        }
    }
    return max_index;
}