#include <stdio.h>
#include<stdlib.h>

int main() {
    int p, r;
    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter number of resources: ");
    scanf("%d", &r);

    int alloc[p][r], max[p][r], need[p][r], available[r], finish[p];

    // --------------------------- INPUT ALLOCATION MATRIX ---------------------------
    printf("\nEnter Allocation Matrix (%d x %d):\n", p, r);
    for (int i = 0; i < p; i++)
        for (int j = 0; j < r; j++)
            scanf("%d", &alloc[i][j]);

    // --------------------------- INPUT MAX MATRIX ---------------------------
    printf("\nEnter Max Matrix (%d x %d):\n", p, r);
    for (int i = 0; i < p; i++)
        for (int j = 0; j < r; j++)
            scanf("%d", &max[i][j]);

    // --------------------------- INPUT AVAILABLE ---------------------------
    printf("\nEnter Available Resources (%d values):\n", r);
    for (int i = 0; i < r; i++)
        scanf("%d", &available[i]);

    // --------------------------- NEED MATRIX ---------------------------
    for (int i = 0; i < p; i++)
        for (int j = 0; j < r; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    int choice;
    printf("\n1. Check Safe State (Banker's Algorithm)\n");
    printf("2. Detect Deadlock\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // -------------------------------- SAFE STATE CHECK --------------------------------
    if (choice == 1) {
        int safeSeq[p], index = 0;

        for (int i = 0; i < p; i++)
            finish[i] = 0;

        for (int k = 0; k < p; k++) {
            for (int i = 0; i < p; i++) {

                if (finish[i] == 0) {
                    int flag = 1;

                    for (int j = 0; j < r; j++) {
                        if (need[i][j] > available[j]) {
                            flag = 0;
                            break;
                        }
                    }

                    if (flag == 1) {
                        for (int j = 0; j < r; j++)
                            available[j] += alloc[i][j];

                        safeSeq[index++] = i;
                        finish[i] = 1;
                    }
                }
            }
        }

        int flag = 1;
        for (int i = 0; i < p; i++)
            if (finish[i] == 0)
                flag = 0;

        if (flag == 1) {
            printf("\nSystem is in a SAFE STATE.\nSafe Sequence: ");
            for (int i = 0; i < p; i++)
                printf("P%d ", safeSeq[i]);
        } else {
            printf("\nSystem is NOT in a safe state.\n");
        }
    }

    // -------------------------------- DEADLOCK DETECTION --------------------------------
    else if (choice == 2) {
        int work[r];

        for (int i = 0; i < r; i++)
            work[i] = available[i];

        for (int i = 0; i < p; i++)
            finish[i] = 0;

        for (int k = 0; k < p; k++) {
            for (int i = 0; i < p; i++) {

                if (finish[i] == 0) {
                    int flag = 1;

                    for (int j = 0; j < r; j++) {
                        if (need[i][j] > work[j]) {
                            flag = 0;
                            break;
                        }
                    }

                    if (flag == 1) {
                        for (int j = 0; j < r; j++)
                            work[j] += alloc[i][j];
                        finish[i] = 1;
                    }
                }
            }
        }

        int deadlock = 0;
        printf("\nProcesses in Deadlock: ");
        for (int i = 0; i < p; i++) {
            if (finish[i] == 0) {
                printf("P%d ", i);
                deadlock = 1;
            }
        }

        if (!deadlock)
            printf("None (No Deadlock)");
    }

    else {
        printf("Invalid Choice!");
    }

    return 0;
}
