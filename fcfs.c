#include <stdio.h>
struct Process {
    int pid,at,bt,ct,tat,wt;
};
int main() {
    int n;
    printf("Number of processes : ");
    scanf("%d", &n);
    struct Process p[100];
    printf("Burst time : ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &p[i].bt);
        p[i].pid = i;
    }
    printf("Arrival time : ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &p[i].at);
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].at > p[j].at || 
               (p[i].at == p[j].at && p[i].pid > p[j].pid)) {
                struct Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }


    int time = 0;
    float totalWT = 0, totalTAT = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].at) time = p[i].at;
        time += p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }
    printf("Gantt Chart : ");
    for (int i = 0; i < n; i++) {
        printf("P%d ", p[i].pid);
    }
    printf("\n");
    printf("Average waiting time: %.2f\n", totalWT / n);
    printf("Average turnaround time : %.2f\n", totalTAT / n);
    return 0;
}
