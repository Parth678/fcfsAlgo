// Online C compiler to run C program online
#include <stdio.h>
#define MAX 100
struct Process{
    int pid,at,bt,pr,vis;
    int ob,ct,tat,wt;
};
struct Queue {
    int arr[MAX];
    int front;
    int rear;
};
int isFull(struct Queue *q) {
    return ((q->rear + 1) % MAX == q->front);
}
void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}
int isEmpty(struct Queue *q) {
    return (q->front == -1);
}
void enqueue(struct Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is FULL! Cannot enqueue %d\n", value);
        return;
    }
    if (q->front == -1)   // first element
        q->front = 0;
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = value;
    printf("Enqueued: %d\n", value);
}

int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is EMPTY! Cannot dequeue\n");
        return -1;
    }
    int data = q->arr[q->front];
    if (q->front == q->rear) {
        // queue becomes empty
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
    return data;
}

int main() {
    
    int n,tq;
    printf("enter number of process and time  quanta");
    scanf("%d %d",&n,&tq);
    struct Process p[n];
    struct Queue q;
    initQueue(&q);
      for (int i = 0; i < n; i++) {
        printf("Enter Arrival Time, Burst Time of %d: ", i+1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].pid = i+1;
        p[i].ob = p[i].bt;
        p[i].vis = 0;
    }
    int completed=0,time=0;
    float avgTAT = 0, avgWT = 0;
    while(completed<n){
        for(int i=0;i<n;i++){
            if(p[i].at<=time && p[i].vis==0){
                enqueue(&q,i);
                p[i].vis=1;
            }
        }
        if (isEmpty(&q)) {
            time++;
            continue;
        }
        int popi=dequeue(&q);
        if(p[popi].bt<=tq ){
            time += p[popi].bt;
            p[popi].bt = 0;
            p[popi].ct = time;
            completed++;

            p[popi].tat = p[popi].ct - p[popi].at;
            p[popi].wt = p[popi].tat - p[popi].ob;

            avgTAT += p[popi].tat;
            avgWT += p[popi].wt;
        }
        else {
            time+=tq;
            p[popi].bt-=tq;
            for (int i = 0; i < n; i++) {
                if (p[i].at <= time && p[i].vis == 0) {
                    enqueue(&q, i);
                    p[i].vis = 1;
                }
            }
            enqueue(&q, popi);
        }
        
    }
     printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].ob, p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage TAT = %.2f", avgTAT / n);
    printf("\nAverage WT = %.2f\n", avgWT / n);
    return 0;
}