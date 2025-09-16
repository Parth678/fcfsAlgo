#include <stdio.h>

int main() {
    int n, m; // n = processes, m = resources
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m], max[n][m], need[n][m];
    int avail[m], total[m];
    int finish[n];

    // Input Allocation matrix
    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Input Max matrix
    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    // Input total resources
    printf("\nEnter Total instances of each resource:\n");
    for (int j = 0; j < m; j++)
        scanf("%d", &total[j]);

    // Compute Available = Total - sum(Allocation)
    for (int j = 0; j < m; j++) {
        int sum = 0;
        for (int i = 0; i < n; i++)
            sum += alloc[i][j];
        avail[j] = total[j] - sum;
    }

    // Compute Need = Max - Alloc
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    // Initialize Finish array
    for (int i = 0; i < n; i++)
        finish[i] = 0;

    int safeSeq[n], count = 0;

    // Banker's safety algorithm
    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > avail[j])
                        break;
                }
                if (j == m) {
                    // This process can finish
                    
                    for (int k = 0; k < m; k++)
                        avail[k] += alloc[i][k]; // release resources
                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (!found) {
            printf("\nSystem is in an UNSAFE STATE (Deadlock possible).\n");
            return 0;
        }
    }

    // If all processes finished safely
    printf("\nSystem is in a SAFE STATE.\nSafe sequence: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    return 0;
}
