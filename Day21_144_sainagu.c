#include <stdio.h>
#include <stdlib.h>

#define MAX 30

int vehicleID[MAX], speedArr[MAX], laneArr[MAX];
int laneCount[4] = {0};
int n;

void inputData() {
    int i;
    printf("Enter number of vehicles: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX) exit(0);

    for (i = 0; i < n; i++) {
        printf("\nVehicle %d ID: ", i+1);
        scanf("%d", &vehicleID[i]);

        printf("Vehicle %d Speed: ", i+1);
        scanf("%d", &speedArr[i]);

        printf("Vehicle %d Lane (1-4): ", i+1);
        scanf("%d", &laneArr[i]);

        if (speedArr[i] <= 0) exit(0);
        if (laneArr[i] < 1 || laneArr[i] > 4) exit(0);

        laneCount[laneArr[i]-1]++;
    }
}

int countSpeedViolations() {
    int i, c = 0;
    for (i = 0; i < n; i++) {
        if (speedArr[i] > 80) c++;
    }
    return c;
}

int countLaneViolations() {
    int i, c = 0, modLane;
    for (i = 0; i < n; i++) {
        modLane = vehicleID[i] % 4;
        if (modLane == 0) modLane = 4;
        if (modLane != laneArr[i]) c++;
    }
    return c;
}

int busiestLane() {
    int i, max = laneCount[0], lane = 1;
    for (i = 1; i < 4; i++) {
        if (laneCount[i] > max) {
            max = laneCount[i];
            lane = i + 1;
        }
    }
    return lane;
}

int leastBusyLane() {
    int i, min = laneCount[0], lane = 1;
    for (i = 1; i < 4; i++) {
        if (laneCount[i] < min) {
            min = laneCount[i];
            lane = i + 1;
        }
    }
    return lane;
}

void displayReport() {
    int i, modLane, speedV, laneV, sev;
    printf("\nVehID\t\t Speed\t\t Lane\t\t SViolation\t\t LViolation\t\t Severity\n");
    for (i = 0; i < n; i++) {
        speedV = speedArr[i] > 80 ? 1 : 0;
        modLane = vehicleID[i] % 4;
        if (modLane == 0) modLane = 4;
        laneV = modLane != laneArr[i] ? 1 : 0;
        sev = abs(modLane - laneArr[i]);
        printf("%d\t\t %d\t\t %d\t\t %d\t\t\t %d\t\t\t %d\n", vehicleID[i], speedArr[i], laneArr[i], speedV, laneV, sev);
    }
}

int main() {
    int spv, lnv, b, l;

    printf("SMART CITY TRAFFIC MONITORING SYSTEM\n\n");
    inputData();

    spv = countSpeedViolations();
    lnv = countLaneViolations();
    b = busiestLane();
    l = leastBusyLane();

    printf("\nTotal Speed Violations: %d\n", spv);
    printf("Total Lane Violations: %d\n", lnv);
    printf("Busiest Lane: %d\n", b);
    printf("Least Busy Lane: %d\n", l);

    displayReport();

    return 0;
}