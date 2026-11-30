#include <stdio.h>

#define MAX 20

void fixed_partition() {
    int partition[MAX], process[MAX], used[MAX] = {0};
    int partitions, processes, choice;

    printf("Enter number of partitions: ");
    scanf("%d", &partitions);

    printf("Enter partition sizes:\n");
    for (int i = 0; i < partitions; i++)
        scanf("%d", &partition[i]);

    printf("Enter number of processes: ");
    scanf("%d", &processes);

    printf("Enter process sizes:\n");
    for (int i = 0; i < processes; i++)
        scanf("%d", &process[i]);

    printf("1. First Fit\n2. Best Fit\n3. Worst Fit\nChoose: ");
    scanf("%d", &choice);

    printf("\nProcess\tSize\tPartition\n");
    for (int i = 0; i < processes; i++) {
        int selected = -1;

        for (int j = 0; j < partitions; j++) {
            if (!used[j] && partition[j] >= process[i]) {
                if (choice == 1) {
                    selected = j;
                    break;
                }
                if (selected == -1 ||
                    (choice == 2 && partition[j] < partition[selected]) ||
                    (choice == 3 && partition[j] > partition[selected]))
                    selected = j;
            }
        }

        if (selected == -1)
            printf("P%d\t%d\tNot allocated\n", i + 1, process[i]);
        else {
            used[selected] = 1;
            printf("P%d\t%d\t%d\n", i + 1, process[i], selected + 1);
        }
    }
}

void variable_partition() {
    int hole[MAX], process[MAX];
    int holes, processes, choice;

    printf("Enter number of free blocks: ");
    scanf("%d", &holes);

    printf("Enter free block sizes:\n");
    for (int i = 0; i < holes; i++)
        scanf("%d", &hole[i]);

    printf("Enter number of processes: ");
    scanf("%d", &processes);

    printf("Enter process sizes:\n");
    for (int i = 0; i < processes; i++)
        scanf("%d", &process[i]);

    printf("1. First Fit\n2. Best Fit\n3. Worst Fit\nChoose: ");
    scanf("%d", &choice);

    printf("\nProcess\tSize\tBlock\n");
    for (int i = 0; i < processes; i++) {
        int selected = -1;

        for (int j = 0; j < holes; j++) {
            if (hole[j] >= process[i]) {
                if (choice == 1) {
                    selected = j;
                    break;
                }
                if (selected == -1 ||
                    (choice == 2 && hole[j] < hole[selected]) ||
                    (choice == 3 && hole[j] > hole[selected]))
                    selected = j;
            }
        }

        if (selected == -1)
            printf("P%d\t%d\tNot allocated\n", i + 1, process[i]);
        else {
            printf("P%d\t%d\t%d\n", i + 1, process[i], selected + 1);
            hole[selected] -= process[i];
        }
    }
}

int main() {
    int choice;

    printf("1. Fixed Partitioning\n2. Variable Partitioning\nChoose: ");
    scanf("%d", &choice);

    if (choice == 1)
        fixed_partition();
    else if (choice == 2)
        variable_partition();
    else
        printf("Invalid choice\n");

    return 0;
}