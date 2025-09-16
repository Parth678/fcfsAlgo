// Online C compiler to run C program online
#include <stdio.h>
#include <limits.h>
struct Process{
    int pid,at,bt,pr;
    int rt,ct,tat,wt;
};
int main() {
    int n;
    printf("Enter the number of process\n");
    scanf("%d",&n);
    struct Process p[n];
    for (int i = 0; i < n; i++) {
        printf("Enter Arrival Time, Burst Time and Priority of P%d: ", i+1);
        scanf("%d %d %d", &p[i].at, &p[i].bt, &p[i].pr);
        p[i].pid = i+1;
        p[i].rt = p[i].bt;
    }
    int completed=0,time=0,prev=-1;
    float avgTAT=0,avgWT=0;
    while(completed<n){
        int idx=-1,highest=INT_MIN;
        for(int i=0;i<n;i++){
            if(p[i].at<=time && p[i].rt>0){
                if(p[i].pr > highest){
                    highest=p[i].pr;
                    idx=i;
                }
                else if(highest==p[i].pr){
                    if(p[i].at<p[idx].at){
                        idx=i;
                    }
                }
            }
        }
        if(idx!=-1){
            p[idx].rt--;
            if(prev!=idx){
                printf(" P%d ", p[idx].pid);
                prev = idx;
            }
            if(p[idx].rt==0){
                completed++;
                p[idx].ct = time + 1;
                p[idx].tat=p[idx].ct-p[idx].at;
                p[idx].wt=p[idx].tat-p[idx].bt;
                avgTAT += p[idx].tat;
                avgWT += p[idx].wt;
            }
        }
        time++;
    }
     printf("\n\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].pr, 
               p[i].ct, p[i].tat, p[i].wt);
    }
    
}