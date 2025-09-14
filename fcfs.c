
#include <stdio.h>
struct Process
{
    int pid, bt, at, ct, tat, wt;
} typedef Process;

int main()
{

    int n;
    scanf("%d", &n);

    Process process[1000];
    printf("Burst time:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &process[i].bt);
        process[i].pid = i + 1;
    }
    printf("Arrival time : ");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &process[i].at);
    }

    // sort process based on arrival time

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (process[j].at > process[j + 1].at)
            {
                Process temp = process[j];
                process[j] = process[j + 1];
                process[j + 1] = temp;
            }
        }
    }
    int time = 0;
    float totalTAT = 0;
    float totalWT = 0;

    for (int i = 0; i < n; i++)
    {

        if (process[i].at > time)
        {
            time = process[i].at;
        }
        time += process[i].bt;
        process[i].ct = time;
        process[i].tat = process[i].ct - process[i].at;
        process[i].wt = process[i].tat - process[i].bt;

        printf("waiting time: %d\n", process[i].wt);
        printf("turnaround time: %d\n", process[i].tat);

        totalTAT += process[i].tat;
        totalWT += process[i].wt;
    }

    printf("Gantt Chart : ");
    for (int i = 0; i < n; i++)
    {
        printf("P%d ", process[i].pid);
    }

    printf("\n");
    printf("Average waiting time: %.2f\n", totalWT / n);
    printf("Average turnaround time : %.2f\n", totalTAT / n);
    return 0;
}
