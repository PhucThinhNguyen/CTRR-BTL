#include "Algo.h"

// TASK 1
int getMinIndexTask12(vector<double>& dist, vector<double>& heuristic, vector<bool>& visited, int n)
{
    double minValue = 10000;
    int minIndex = 10000;
    double minH = 10000;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] + heuristic[i] < minValue) {
            minValue = dist[i] + heuristic[i];
            minIndex = i;
            minH = heuristic[i];
        }
        else if (!visited[i] && dist[i] + heuristic[i] == minValue && heuristic[i] < minH) {
            minIndex = i;
            minH = heuristic[i];
        }
    }

    return minIndex;
}

void calculateHeuristicBFS(double adjMatrix[100][100], int n, int goal, vector<double>& heuristic)
{
    vector<bool> visited(n, false);
    vector<int> queue{goal};
    vector<vector<int>> adj(n);

    double revAdjMatrix[100][100];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            revAdjMatrix[j][i] = adjMatrix[i][j];
        }
    }

    visited[goal] = true;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (revAdjMatrix[i][j] != 0)
                adj[i].push_back(j);
        }
    }

    int head = 0;

    heuristic[goal] = 0;
    while (head < queue.size()) {
        int V = queue[head];
        head++;
        for (int adjNode : adj[V]) {
            if (!visited[adjNode]) {
                visited[adjNode] = true;
                queue.push_back(adjNode);
                heuristic[adjNode] = heuristic[V] + 1;
            }
        }
    }
}

PathNode* findSocialPath(double adjMatrix[100][100], int startPerson, int goalPerson)
{
    vector<double> heuristic(100);
    int n = 100;
    vector<double> dist(n);
    vector<bool> visited(n, false);
    vector<int> parent(n);

    for (int i = 0; i < n; i++) {
        dist[i] = 10000;
        parent[i] = i;
    }
    dist[startPerson] = 0;

    calculateHeuristicBFS(adjMatrix, n, goalPerson, heuristic);

    for (int i = 0; i < n; i++) {
        int V = getMinIndexTask12(dist, heuristic, visited, n);

        if (V == 10000)
            break;

        visited[V] = true;

        if (V == goalPerson) {
            break;
        }

        for (int adj = 0; adj < n; adj++) {
            if (!visited[adj] && adjMatrix[V][adj] != 0 && dist[adj] > dist[V] + 1) {
                dist[adj] = dist[V] + 1;
                parent[adj] = V;
            }
        }
    }

    int cur = goalPerson;
    PathNode* head = nullptr;

    if (dist[goalPerson] >= 10000) {
        return nullptr;
    }

    while (true) {
        PathNode* newNode = new PathNode;
        newNode->name = to_string(cur);
        newNode->f = dist[cur] + heuristic[cur];
        newNode->g = dist[cur];
        newNode->h = heuristic[cur];
        newNode->next = head;

        head = newNode;

        if (cur == startPerson) {
            break;
        }
        cur = parent[cur];
    }

    return head;
}

// TASK 2
void calculateHeuristicTask2(vector<double>& heuristic, int coords[100][2], int mode, int goalPoint, int n)
{
    for (int i = 0; i < n; i++) {
        switch (mode) {
            case 1:
                heuristic[i] = abs(coords[i][0] - coords[goalPoint][0]) + abs(coords[i][1] - coords[goalPoint][1]);
                break;
            case 2:
                heuristic[i] = sqrt(pow(coords[i][0] - coords[goalPoint][0], 2) + pow(coords[i][1] - coords[goalPoint][1], 2));
                break;
            case 3:
                heuristic[i] = max(abs(coords[i][0] - coords[goalPoint][0]), abs(coords[i][1] - coords[goalPoint][1]));
                break;
            default:
                return;
        }
    }
}

PathNode* findDronePath(
    double weightMatrix[100][100], int coords[100][2],
    int startPoint, int goalPoint, int mode)
{
    int n = 100;
    vector<double> heuristic(100);
    vector<bool> visited(n, false);
    vector<double> dist(n);
    vector<int> parent(n);

    for (int i = 0; i < 100; i++) {
        dist[i] = 10000;
        parent[i] = i;
    }

    dist[startPoint] = 0;

    calculateHeuristicTask2(heuristic, coords, mode, goalPoint, n);

    for (int i = 0; i < n; i++) {
        int V = getMinIndexTask12(dist, heuristic, visited, n);

        if (V == 10000)
            break;

        visited[V] = true;

        if (V == goalPoint) {
            break;
        }

        for (int adj = 0; adj < n; adj++) {
            if (!visited[adj] && weightMatrix[V][adj] != 0 && dist[adj] > dist[V] + weightMatrix[V][adj]) {
                dist[adj] = dist[V] + weightMatrix[V][adj];
                parent[adj] = V;
            }
        }
    }

    int cur = goalPoint;
    PathNode* head = nullptr;

    if (dist[goalPoint] >= 10000)
        return nullptr;

    while (true) {
        PathNode* newNode = new PathNode;
        newNode->name = "(" + to_string(coords[cur][0]) + "," + to_string(coords[cur][1]) + ")";
        newNode->f = dist[cur] + heuristic[cur];
        newNode->g = dist[cur];
        newNode->h = heuristic[cur];
        newNode->next = head;

        head = newNode;

        if (cur == startPoint)
            break;

        cur = parent[cur];
    }

    return head;
}

// TASK 3
int getMinIndexTask34(vector<bool>& visited, vector<double>& dist, vector<double>& heuristic, int m, int n)
{
    double minValue = 10000;
    int minIndex = 10000;
    double minH = 10000;

    for (int i = 0; i < m * n; i++) {
        if (!visited[i] && dist[i] + heuristic[i] < minValue) {
            minValue = dist[i] + heuristic[i];
            minIndex = i;
            minH = heuristic[i];
        }
        else if (!visited[i] && dist[i] + heuristic[i] == minValue && heuristic[i] < minH) {
            minH = heuristic[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void calculateHeuristicTask34(vector<double>& heuristic, int m, int n, int X, int Y, int mode)
{
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            switch (mode) {
                case 1:
                    heuristic[i * n + j] = abs(i - X) + abs(j - Y);
                    break;
                case 2:
                    heuristic[i * n + j] = max(abs(i - X), abs(j - Y));
                    break;

                default:
                    return;
            }
        }
    }
}

PathNode* findWarehousePath(int warehouse[100][100], int m, int n, int startX, int startY, int goalX, int goalY, int mode)
{
    vector<bool> visited(m * n, false);
    vector<double> dist(m * n);
    vector<int> parent(m * n);
    vector<double> heuristic(n * m);
    vector<vector<double>> adjMatrix(m * n, vector<double>(m * n, 0));
    vector<vector<string>> movement(m * n, vector<string>(m * n, ""));
    vector<string> lastMovement(m * n, "");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (warehouse[i][j] == 1) continue;

            if (j + 1 < n && warehouse[i][j + 1] == 0) {
                adjMatrix[i * n + j][i * n + j + 1] = 1;
                movement[i * n + j][i * n + j + 1] = "Right";
            }

            if (j - 1 >= 0 && warehouse[i][j - 1] == 0) {
                adjMatrix[i * n + j][i * n + j - 1] = 1;
                movement[i * n + j][i * n + j - 1] = "Left";
            }
            if (i + 1 < m && warehouse[i + 1][j] == 0) {
                adjMatrix[i * n + j][(i + 1) * n + j] = 1;
                movement[i * n + j][(i + 1) * n + j] = "Down";
            }

            if (i - 1 >= 0 && warehouse[i - 1][j] == 0) {
                adjMatrix[i * n + j][(i - 1) * n + j] = 1;
                movement[i * n + j][(i - 1) * n + j] = "Up";
            }

            if (i + 1 < m && j + 1 < n && warehouse[i + 1][j + 1] == 0) {
                adjMatrix[i * n + j][(i + 1) * n + j + 1] = 1.5;
                movement[i * n + j][(i + 1) * n + j + 1] = "Down-Right";
            }

            if (i - 1 >= 0 && j - 1 >= 0 && warehouse[i - 1][j - 1] == 0) {
                adjMatrix[i * n + j][(i - 1) * n + j - 1] = 1.5;
                movement[i * n + j][(i - 1) * n + j - 1] = "Up-Left";
            }

            if (i - 1 >= 0 && j + 1 < n && warehouse[i - 1][j + 1] == 0) {
                adjMatrix[i * n + j][(i - 1) * n + j + 1] = 1.5;
                movement[i * n + j][(i - 1) * n + j + 1] = "Up-Right";
            }

            if (i + 1 < m && j - 1 >= 0 && warehouse[i + 1][j - 1] == 0) {
                adjMatrix[i * n + j][(i + 1) * n + j - 1] = 1.5;
                movement[i * n + j][(i + 1) * n + j - 1] = "Down-Left";
            }
        }
    }

    calculateHeuristicTask34(heuristic, m, n, goalX, goalY, mode);
    for (int i = 0; i < m * n; i++) {
        dist[i] = 10000;
        parent[i] = i;
    }
    dist[startX * n + startY] = 0;

    for (int i = 0; i < m * n; i++) {
        int V = getMinIndexTask34(visited, dist, heuristic, m, n);
        if (V == 10000)
            break;

        visited[V] = true;

        for (int adj = 0; adj < m * n; adj++) {
            if (!visited[adj] && adjMatrix[V][adj] != 0 && dist[adj] > adjMatrix[V][adj] + dist[V]) {
                dist[adj] = adjMatrix[V][adj] + dist[V];
                lastMovement[adj] = movement[V][adj];
                parent[adj] = V;
            }
        }
    }

    int cur = goalX * n + goalY;
    if (dist[cur] >= 10000)
        return nullptr;

    PathNode* head = nullptr;

    while (cur != startX * n + startY) {
        PathNode* newNode = new PathNode;
        newNode->name = lastMovement[cur];
        newNode->f = dist[cur] + heuristic[cur];
        newNode->h = heuristic[cur];
        newNode->g = dist[cur];

        newNode->next = head;
        head = newNode;

        cur = parent[cur];
    }

    return head;
}

// TASK 4
void buildNodeName(vector<string>& nodeName, int m, int n)
{
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            nodeName[i * n + j] = "(" + to_string(i) + ", " + to_string(j) + ")";
        }
    }
}

void calculateWeightMatrix(int floorPlan[][100], int m, int n, double weightMatrix[][100])
{
    for (int i = 0; i < m * n; i++) {
        for (int j = 0; j < m * n; j++) {
            weightMatrix[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (floorPlan[i][j] == 1)
                continue;

            if (j + 1 < n && floorPlan[i][j + 1] == 0) {
                weightMatrix[i * n + j][i * n + j + 1] = 1;
            }

            if (j - 1 >= 0 && floorPlan[i][j - 1] == 0) {
                weightMatrix[i * n + j][i * n + j - 1] = 1;
            }

            if (i + 1 < m && floorPlan[i + 1][j] == 0) {
                weightMatrix[i * n + j][(i + 1) * n + j] = 1;
            }

            if (i - 1 >= 0 && floorPlan[i - 1][j] == 0) {
                weightMatrix[i * n + j][(i - 1) * n + j] = 1;
            }

            if (i + 1 < m && j + 1 < n && floorPlan[i + 1][j + 1] == 0) {
                weightMatrix[i * n + j][(i + 1) * n + j + 1] = 1.5;
            }

            if (i - 1 >= 0 && j - 1 >= 0 && floorPlan[i - 1][j - 1] == 0) {
                weightMatrix[i * n + j][(i - 1) * n + j - 1] = 1.5;
            }

            if (i + 1 < m && j - 1 >= 0 && floorPlan[i + 1][j - 1] == 0) {
                weightMatrix[i * n + j][(i + 1) * n + j - 1] = 1.5;
            }

            if (i - 1 >= 0 && j + 1 < n && floorPlan[i - 1][j + 1] == 0) {
                weightMatrix[i * n + j][(i - 1) * n + j + 1] = 1.5;
            }
        }
    }
}

PathNode* findEvacuationPath(int floorPlan[100][100], int m, int n, int startX,
                             int startY, int exitX, int exitY, double weightMatrix[100][100], int mode)
{
    vector<bool> visited(m * n, false);
    vector<double> heuristic(m * n);
    vector<double> dist(m * n);
    vector<int> parent(m * n);
    vector<string> nodeName(m * n, "");
    for (int i = 0; i < m * n; i++) {
        dist[i] = 10000;
        parent[i] = i;
    }

    dist[startX * n + startY] = 0;

    calculateWeightMatrix(floorPlan, m, n, weightMatrix);

    buildNodeName(nodeName, m, n);

    calculateHeuristicTask34(heuristic, m, n, exitX, exitY, mode);

    for (int i = 0; i < m * n; i++) {
        int V = getMinIndexTask34(visited, dist, heuristic, m, n);

        if (V == 10000)
            break;

        visited[V] = true;

        for (int adj = 0; adj < m * n; adj++) {
            if (!visited[adj] && weightMatrix[V][adj] != 0 && dist[adj] > dist[V] + weightMatrix[V][adj]) {
                dist[adj] = dist[V] + weightMatrix[V][adj];
                parent[adj] = V;
            }
        }
    }

    int cur = exitX * n + exitY;
    PathNode* head = nullptr;
    if (cur >= 10000)
        return nullptr;

    while (true) {
        PathNode* newNode = new PathNode;
        newNode->name = nodeName[cur];
        newNode->f = dist[cur] + heuristic[cur];
        newNode->g = dist[cur];
        newNode->h = heuristic[cur];

        newNode->next = head;
        head = newNode;

        if (cur == startX * n + startY)
            break;

        cur = parent[cur];
    }

    return head;
}

void printWeightMatrix(double weightMatrix[100][100], int m, int n)
{
    cout << "\nWeight Matrix:\n";
    for (int i = 0; i < m * n; i++) {
        for (int j = 0; j < m * n; j++) {
            cout << weightMatrix[i][j] << " ";
        }
        cout << '\n';
    }
}
