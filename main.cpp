#include "Algo.h"

int main()
{
    // TASK 1
    cout << "---TASK 1---\n";
    double socialNetwork[100][100] = {
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0}};

    int task1Start = 0;
    int task1End = 4;
    PathNode* socialPath = findSocialPath(socialNetwork, task1Start, task1End);
    printPath(socialPath);

    // TASK 2
    cout << "\n---TASK 2---\n";
    double droneWeightMatrix[100][100] = {
        {0.0, 2.5, 2.5, 0.0, 0.0},
        {2.5, 0.0, 0.0, 1.5, 0.0},
        {2.5, 0.0, 0.0, 0.0, 3.5},
        {0.0, 1.5, 0.0, 0.0, 2.5},
        {0.0, 0.0, 3.5, 2.5, 0.0}};

    int coords[100][2] = {
        {0, 0},
        {1, 2},
        {2, 1},
        {2, 3},
        {4, 4}};

    int task2Start = 0;
    int task2End = 4;

    // Mode 1
    cout << "- Mode 1\n";
    int task2Mode = 1;
    PathNode* dronePath1 = findDronePath(droneWeightMatrix, coords, task2Start, task2End, task2Mode);
    printPath(dronePath1);

    // Mode 2
    cout << "\n- Mode 2\n";
    task2Mode = 2;
    PathNode* dronePath2 = findDronePath(droneWeightMatrix, coords, task2Start, task2End, task2Mode);
    printPath(dronePath2);

    // Mode 3
    cout << "\n- Mode 3\n";
    task2Mode = 3;
    PathNode* dronePath3 = findDronePath(droneWeightMatrix, coords, task2Start, task2End, task2Mode);
    printPath(dronePath3);

    // TASK 3
    cout << "\n---TASK 3---\n";

    int warehouse[100][100] = {
        {0, 0, 0},
        {1, 0, 0},
        {1, 1, 0}};

    int task3_m = 3;
    int task3_n = 3;
    int task3_startX = 0;
    int task3_startY = 0;
    int task3_goalX = 2;
    int task3_goalY = 2;

    // Mode 1
    cout << "- Mode 1\n";
    int task3_mode = 1;
    PathNode* warehousePath1 = findWarehousePath(warehouse, task3_m, task3_n, task3_startX, task3_startY, task3_goalX, task3_goalY, task3_mode);
    printPath(warehousePath1);

    // Mode 2
    cout << "\n- Mode 2\n";
    task3_mode = 2;
    PathNode* warehousePath2 = findWarehousePath(warehouse, task3_m, task3_n, task3_startX, task3_startY, task3_goalX, task3_goalY, task3_mode);
    printPath(warehousePath2);

    // TASK 4
    cout << "\n---TASK 4---\n";
    int floorPlan[100][100] = {
        {0, 0, 1},
        {1, 0, 0},
        {0, 0, 1}};

    int task4_m = 3;
    int task4_n = 3;
    int task4_startX = 0;
    int task4_startY = 0;
    int task4_exitX = 2;
    int task4_exitY = 0;
    double weightMatrix[100][100];

    // Mode 1
    cout << "- Mode 1\n";
    int task4_mode = 1;
    PathNode* evacuationPath1 = findEvacuationPath(floorPlan, task4_m, task4_n, task4_startX, task4_startY, task4_exitX, task4_exitY, weightMatrix, task4_mode);
    printPath(evacuationPath1);
    printWeightMatrix(weightMatrix, task4_m, task4_n);

    // Mode 2
    cout << "\n- Mode 2\n";
    task4_mode = 2;
    PathNode* evacuationPath2 = findEvacuationPath(floorPlan, task4_m, task4_n, task4_startX, task4_startY, task4_exitX, task4_exitY, weightMatrix, task4_mode);
    printPath(evacuationPath2);
    printWeightMatrix(weightMatrix, task4_m, task4_n);

    return 0;
}
