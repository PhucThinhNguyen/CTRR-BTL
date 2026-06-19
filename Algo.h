#ifndef ALGO_H
#define ALGO_H

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "PathNode.h"

using namespace std;

PathNode* findSocialPath(double adjMatrix[100][100], int startPerson, int goalPerson);

PathNode* findDronePath(double weightMatrix[100][100], int coords[100][2], int startPoint, int goalPoint, int mode);

PathNode* findWarehousePath(int warehouse[100][100], int m, int n, int startX, int startY, int goalX, int goalY, int mode);

PathNode* findEvacuationPath(int floorPlan[100][100], int m, int n, int startX, int startY, int exitX, int exitY, double weightMatrix[100][100], int mode);

int getMinIndexTask12(vector<double>& dist, vector<double>& heuristic, vector<bool>& visited, int n);

void calculateHeuristicBFS(double adjMatrix[100][100], int n, int goal, vector<double>& heuristic);

void calculateHeuristicTask2(vector<double>& heuristic, int coords[100][2], int mode, int goalPoint, int n);

int getMinIndexTask34(vector<bool>& visited, vector<double>& dist, vector<double>& heuristic, int m, int n);

void calculateHeuristicTask34(vector<double>& heuristic, int m, int n, int X, int Y, int mode);

void printWeightMatrix(double weightMatrix[100][100], int m, int n);

#endif
