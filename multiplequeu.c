// Online C compiler to run C program online
#include <stdio.h>
#include <limits.h>
struct Process{
    int pid,at,bt,pr,sc;
    int rt,ct,tat,wt;
};

int main()
{
    int n;
    printf("Enter the number of process\n");
    scanf("%d",&n);
    struct Process p[n];
    for (int i = 0; i < n; i++) {
        printf("Enter Arrival Time, Burst Time and Priority of P%d: ", i+1);
        scanf("%d %d %d", &p[i].at, &p[i].bt,&p[i].sc);
        p[i].pid = i+1;
    }
    int time=0,completed=0;
    float avgTAT = 0, avgWT = 0;
    while(completed<n)
    {
        int idx=-1;
        for(int i=0;i<n;i++)
        {
            if(p[i].at<=time && p[i].ct==0 && p[i].sc==1)
            {
                idx=i;
                break;
            }
        }
        if(idx==-1)
        {
            for(int i=0;i<n;i++)
            {
                if(p[i].at<=time && p[i].ct==0 && p[i].sc==0)
                {
                    idx=i;
                    break;
                }
            }
        }
        if(idx!=-1) 
        {
            time+=p[idx].bt;
            p[idx].ct=time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            avgTAT += p[idx].tat;
            avgWT += p[idx].wt;
            completed++;
        }
        else
        {
            time++;
        }
    }
    printf("\n\nPID\tAT\tBT\tClass\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%s\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               (p[i].sc == 1 ? "System" : "User"),
               p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage TAT = %.2f\n", avgTAT / n);
    printf("Average WT  = %.2f\n", avgWT / n);
    
    return 0;
    
}