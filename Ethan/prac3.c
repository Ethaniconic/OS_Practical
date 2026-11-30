#include <stdio.h>

int main() 
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], AT[n], BT[n], CT[n], TAT[n], WT[n];

    // Input
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter AT and BT for P%d: ", pid[i]);
        scanf("%d %d", &AT[i], &BT[i]);
    }

    // Sort processes according to Arrival Time
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (AT[i] > AT[j]) {
                // Swap AT
                int temp = AT[i];
                AT[i] = AT[j];
                AT[j] = temp;

                // Swap BT
                temp = BT[i];
                BT[i] = BT[j];
                BT[j] = temp;

                // Swap Process ID
                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    // Calculate Completion Time
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            CT[i] = AT[i] + BT[i];
        } 
        else {
            if (AT[i] > CT[i - 1]) {
                CT[i] = AT[i] + BT[i];
            } 
            else {
                CT[i] = CT[i - 1] + BT[i];
            }
        }
    }

    for (int i = 0; i < n; i++) {
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], AT[i], BT[i], CT[i], TAT[i], WT[i]);
    }

    return 0;
}