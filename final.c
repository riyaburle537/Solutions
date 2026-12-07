Q01.c
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define INF 9999

int main() {
    int graph[N][N] = {
        {0, 2, 4, 0, 0},
        {2, 0, 0, 3, 0},
        {4, 0, 0, 2, 6},
        {0, 3, 2, 0, 2},
        {0, 0, 6, 2, 0}
    };

    char name[N] = {'S', 'A', 'B', 'C', 'G'};

    int x[N] = {0, 2, 0, 4, 5};
    int y[N] = {0, 0, 1, 0, 0};

    int g[N], h[N], parent[N], closed[N] = {0};
    int start = 0, goal = 4;
    int iteration = 1;

    for (int i = 0; i < N; i++) {
        g[i] = INF;
        parent[i] = -1;

        // Manhattan distance heuristic
        h[i] = abs(x[i] - x[goal])
             + abs(y[i] - y[goal]);
    }

    g[start] = 0;

    while (1) {
        int u = -1, min = INF;

        // Select node with minimum f = g + h
        for (int i = 0; i < N; i++) {
            if (!closed[i] && g[i] != INF &&
                g[i] + h[i] < min) {
                min = g[i] + h[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        closed[u] = 1;

        // Update neighbouring nodes
        if (u != goal) {
            for (int v = 0; v < N; v++) {
                if (graph[u][v] && !closed[v]) {
                    int cost = g[u] + graph[u][v];

                    if (cost < g[v]) {
                        g[v] = cost;
                        parent[v] = u;
                    }
                }
            }
        }

        printf("\nIteration %d\n", iteration++);
        printf("Selected: %c\n", name[u]);

        printf("Open List: ");
        for (int i = 0; i < N; i++) {
            if (!closed[i] && g[i] != INF)
                printf("%c(f=%d) ", name[i], g[i] + h[i]);
        }

        printf("\nClosed List: ");
        for (int i = 0; i < N; i++) {
            if (closed[i])
                printf("%c ", name[i]);
        }
        printf("\n");

        if (u == goal)
            break;
    }

    if (!closed[goal]) {
        printf("\nNo route found.\n");
        return 0;
    }

    int path[N], count = 0;

    for (int i = goal; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nOptimal Path: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%c", name[path[i]]);
        if (i > 0)
            printf(" -> ");
    }

    printf("\nMinimum Travel Time: %d minutes\n", g[goal]);

    return 0;
}


Q02.c
#include <stdio.h>

char board[4][4];

void display() {
    printf("\n1 2 3 4\n");

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
            printf("%c ", board[i][j]);
        printf("\n");
    }
}

int win(char p) {
    int dr[] = {0, 1, 1, 1};
    int dc[] = {1, 0, 1, -1};

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            for (int d = 0; d < 4; d++) {
                int x = r + 2 * dr[d];
                int y = c + 2 * dc[d];

                if (x >= 0 && x < 4 &&
                    y >= 0 && y < 4) {

                    if (board[r][c] == p &&
                        board[r+dr[d]][c+dc[d]] == p &&
                        board[x][y] == p)
                        return 1;
                }
            }
        }
    }
    return 0;
}

int main() {
    int col, moves = 0;
    char player = 'X';

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            board[i][j] = '.';

    while (moves < 16) {
        display();

        printf("Player %c, enter column: ", player);

        if (scanf("%d", &col) != 1)
            return 0;

        col--;

        if (col < 0 || col >= 4 ||
            board[0][col] != '.') {
            printf("Invalid move!\n");
            continue;
        }

        for (int r = 3; r >= 0; r--) {
            if (board[r][col] == '.') {
                board[r][col] = player;
                break;
            }
        }

        moves++;

        if (win(player)) {
            display();
            printf("Player %c wins!\n", player);
            return 0;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    display();
    printf("Game Draw!\n");

    return 0;
}

Q03.c

#include <stdio.h>

#define N 6

int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,0,0},
    {1,0,0,0,0,1},
    {0,1,0,0,1,0},
    {0,0,0,1,0,1},
    {0,0,1,0,1,0}
};

int search(int start, int goal, int bfs) {
    int visited[N] = {0};
    int parent[N], path[N];
    int arr[N], front = 0, rear = 0;
    int count = 0, found = 0;

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    arr[rear++] = start;
    visited[start] = 1;

    printf("\n%s Traversal: ", bfs ? "BFS" : "DFS");

    while (front < rear) {
        int u;

        if (bfs)
            u = arr[front++];
        else
            u = arr[--rear];

        printf("%c ", 'A' + u);

        if (u == goal) {
            found = 1;
            break;
        }

        for (int i = 0; i < N; i++) {
            int v = bfs ? i : N - 1 - i;

            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                arr[rear++] = v;
            }
        }
    }

    if (!found) {
        printf("\nNo path found\n");
        return -1;
    }

    for (int i = goal; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nPath: ");

    for (int i = count - 1; i >= 0; i--)
        printf("%c ", 'A' + path[i]);

    printf("\nNumber of edges: %d\n", count - 1);

    return count - 1;
}

int main() {
    int bfs = search(0, 5, 1);
    int dfs = search(0, 5, 0);

    if (bfs >= 0 && dfs >= 0) {
        printf("\nBFS path length: %d", bfs);
        printf("\nDFS path length: %d", dfs);
        printf("\nBFS guarantees the shortest path.");
    }

    return 0;
}

Q04.c

#include <stdio.h>

#define N 6

char *name[N] = {
    "Pharmacy", "Reception", "Lift",
    "Corridor", "Ward", "Patient Room"
};

int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,0,0},
    {1,0,0,0,0,1},
    {0,1,0,0,1,0},
    {0,0,0,1,0,1},
    {0,0,1,0,1,0}
};

int search(int bfs) {
    int visited[N] = {0};
    int parent[N], arr[N], path[N];
    int front = 0, rear = 0;
    int explored = 0, count = 0;
    int found = 0;

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    arr[rear++] = 0;
    visited[0] = 1;

    printf("\n%s Traversal:\n", bfs ? "BFS" : "DFS");

    while (front < rear) {
        int u = bfs ? arr[front++] : arr[--rear];

        printf("%s\n", name[u]);
        explored++;

        if (u == 5) {
            found = 1;
            break;
        }

        for (int i = 0; i < N; i++) {
            int v = bfs ? i : N - 1 - i;

            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                arr[rear++] = v;
            }
        }
    }

    if (found) {
        for (int i = 5; i != -1; i = parent[i])
            path[count++] = i;

        printf("\nRoute: ");

        for (int i = count - 1; i >= 0; i--) {
            printf("%s", name[path[i]]);
            if (i > 0)
                printf(" -> ");
        }
    } else {
        printf("\nNo route found");
    }

    printf("\nNodes explored: %d\n", explored);

    return explored;
}

int main() {
    int bfs = search(1);
    int dfs = search(0);

    printf("\nComparison:\n");
    printf("BFS explored: %d nodes\n", bfs);
    printf("DFS explored: %d nodes\n", dfs);

    if (bfs < dfs)
        printf("BFS explored fewer nodes.");
    else if (dfs < bfs)
        printf("DFS explored fewer nodes.");
    else
        printf("Both explored equal nodes.");

    return 0;
}

Q05.c

#include <stdio.h>

#define N 6

int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,0,0},
    {1,0,0,0,1,0},
    {0,1,0,0,1,0},
    {0,0,1,1,0,0},
    {0,0,0,0,0,0}
};

void search(int bfs) {
    int visited[N] = {0};
    int parent[N], arr[N], path[N];
    int front = 0, rear = 0;
    int start = 0, goal = 4, count = 0;

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    arr[rear++] = start;
    visited[start] = 1;

    printf("\n%s Traversal: ", bfs ? "BFS" : "DFS");

    while (front < rear) {
        int u = bfs ? arr[front++] : arr[--rear];

        printf("%d ", u);

        for (int i = 0; i < N; i++) {
            int v = bfs ? i : N - 1 - i;

            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                arr[rear++] = v;
            }
        }
    }

    if (visited[goal]) {
        printf("\nWater can reach target junction.");

        for (int i = goal; i != -1; i = parent[i])
            path[count++] = i;

        printf("\nPath: ");

        for (int i = count - 1; i >= 0; i--)
            printf("%d ", path[i]);
    } else {
        printf("\nTarget is unreachable.");
    }

    printf("\nUnreachable junctions: ");

    int any = 0;

    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            printf("%d ", i);
            any = 1;
        }
    }

    if (!any)
        printf("None");

    printf("\n");
}

int main() {
    search(1);
    search(0);

    return 0;
}

Q06.c

#include <stdio.h>

#define N 5
#define INF 9999

int main() {
    int graph[N][N] = {
        {0,1,4,0,0},
        {1,0,0,2,0},
        {4,0,0,1,5},
        {0,2,1,0,3},
        {0,0,5,3,0}
    };

    int h[N] = {5,4,3,2,0};
    int g[N], parent[N], closed[N] = {0};
    int start = 0, goal = 4;
    int iteration = 1;

    for (int i = 0; i < N; i++) {
        g[i] = INF;
        parent[i] = -1;
    }

    g[start] = 0;

    while (1) {
        int u = -1, min = INF;

        for (int i = 0; i < N; i++) {
            if (!closed[i] && g[i] != INF &&
                g[i] + h[i] < min) {

                min = g[i] + h[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        closed[u] = 1;

        if (u != goal) {
            for (int v = 0; v < N; v++) {
                if (graph[u][v] && !closed[v]) {
                    int cost = g[u] + graph[u][v];

                    if (cost < g[v]) {
                        g[v] = cost;
                        parent[v] = u;
                    }
                }
            }
        }

        printf("\nIteration %d\n", iteration++);
        printf("Open List: ");

        for (int i = 0; i < N; i++)
            if (!closed[i] && g[i] != INF)
                printf("%d(f=%d) ", i, g[i]+h[i]);

        printf("\nClosed List: ");

        for (int i = 0; i < N; i++)
            if (closed[i])
                printf("%d ", i);

        printf("\n");

        if (u == goal)
            break;
    }

    if (!closed[goal]) {
        printf("No path found");
        return 0;
    }

    int path[N], count = 0;

    for (int i = goal; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nOptimal Path: ");

    for (int i = count - 1; i >= 0; i--)
        printf("%d ", path[i]);

    printf("\nTotal Distance: %d\n", g[goal]);

    return 0;
}

Q06B.c

#include <stdio.h>
#include <stdlib.h>

#define N 6
#define SIZE 36
#define INF 9999

int grid[N][N] = {
    {0,1,0,0,0,0},
    {0,1,0,1,1,0},
    {0,1,0,0,1,0},
    {0,1,1,0,0,0},
    {0,1,1,0,0,0},
    {0,0,0,0,0,0}
};

int h(int node) {
    return abs(node / N - 5) +
           abs(node % N - 5);
}

int main() {
    int g[SIZE], parent[SIZE];
    int closed[SIZE] = {0};
    int start = 0, goal = 35;
    int iteration = 1;

    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    for (int i = 0; i < SIZE; i++) {
        g[i] = INF;
        parent[i] = -1;
    }

    g[start] = 0;

    while (1) {
        int u = -1, min = INF;

        for (int i = 0; i < SIZE; i++) {
            if (!closed[i] && g[i] != INF &&
                g[i] + h(i) < min) {
                min = g[i] + h(i);
                u = i;
            }
        }

        if (u == -1)
            break;

        closed[u] = 1;

        if (u != goal) {
            for (int d = 0; d < 4; d++) {
                int r = u / N + dr[d];
                int c = u % N + dc[d];

                if (r >= 0 && r < N &&
                    c >= 0 && c < N &&
                    grid[r][c] == 0) {

                    int v = r * N + c;

                    if (!closed[v] && g[u]+1 < g[v]) {
                        g[v] = g[u] + 1;
                        parent[v] = u;
                    }
                }
            }
        }

        printf("\nIteration %d\n", iteration++);
        printf("Open: ");

        for (int i = 0; i < SIZE; i++)
            if (!closed[i] && g[i] != INF)
                printf("(%d,%d) ", i/N, i%N);

        printf("\nClosed: ");

        for (int i = 0; i < SIZE; i++)
            if (closed[i])
                printf("(%d,%d) ", i/N, i%N);

        printf("\n");

        if (u == goal)
            break;
    }

    if (!closed[goal]) {
        printf("No path found");
        return 0;
    }

    for (int i = goal; i != -1; i = parent[i])
        grid[i/N][i%N] = 2;

    printf("\nOptimal Path Grid:\n");

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (r == 0 && c == 0)
                printf("S ");
            else if (r == 5 && c == 5)
                printf("G ");
            else if (grid[r][c] == 2)
                printf("* ");
            else
                printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    printf("Shortest Distance: %d\n", g[goal]);

    return 0;
}


Q07.c  
#include <stdio.h>

#define N 5
#define INF 9999

int main() {
    char *name[N] = {
        "Hotel", "Museum", "Park",
        "Market", "Destination"
    };

    int graph[N][N] = {
        {0,1,4,0,0},
        {1,0,0,2,0},
        {4,0,0,1,5},
        {0,2,1,0,3},
        {0,0,5,3,0}
    };

    int h[N] = {5,4,3,2,0};
    int g[N], parent[N], closed[N] = {0};
    int iteration = 1;

    for (int i = 0; i < N; i++) {
        g[i] = INF;
        parent[i] = -1;
    }

    g[0] = 0;

    while (1) {
        int u = -1, min = INF;

        for (int i = 0; i < N; i++) {
            if (!closed[i] && g[i] != INF &&
                g[i]+h[i] < min) {
                min = g[i]+h[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        closed[u] = 1;

        if (u != 4) {
            for (int v = 0; v < N; v++) {
                if (graph[u][v] && !closed[v] &&
                    g[u]+graph[u][v] < g[v]) {

                    g[v] = g[u]+graph[u][v];
                    parent[v] = u;
                }
            }
        }

        printf("\nIteration %d\n", iteration++);
        printf("Open List: ");

        for (int i = 0; i < N; i++)
            if (!closed[i] && g[i] != INF)
                printf("%s ", name[i]);

        printf("\nClosed List: ");

        for (int i = 0; i < N; i++)
            if (closed[i])
                printf("%s ", name[i]);

        printf("\n");

        if (u == 4)
            break;
    }

    if (!closed[4]) {
        printf("No route found");
        return 0;
    }

    int path[N], count = 0;

    for (int i = 4; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nRecommended Route: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%s", name[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Distance: %d km\n", g[4]);

    return 0;
}

Q08.c  
#include <stdio.h>

#define N 5
#define INF 9999

int main() {
    char *name[N] = {
        "Hotel", "Museum", "Park",
        "Market", "Destination"
    };

    int graph[N][N] = {
        {0,1,4,0,0},
        {1,0,0,2,0},
        {4,0,0,1,5},
        {0,2,1,0,3},
        {0,0,5,3,0}
    };

    int h[N] = {5,4,3,2,0};
    int open[N] = {0};
    int closed[N] = {0};
    int parent[N], cost[N] = {0};

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    open[0] = 1;

    printf("Traversal: ");

    while (1) {
        int u = -1, min = INF;

        // Greedy uses only heuristic h
        for (int i = 0; i < N; i++) {
            if (open[i] && !closed[i] &&
                h[i] < min) {

                min = h[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        open[u] = 0;
        closed[u] = 1;

        printf("%s ", name[u]);

        if (u == 4)
            break;

        for (int v = 0; v < N; v++) {
            if (graph[u][v] &&
                !closed[v] && !open[v]) {

                open[v] = 1;
                parent[v] = u;
                cost[v] = cost[u]+graph[u][v];
            }
        }
    }

    if (!closed[4]) {
        printf("\nNo route found");
        return 0;
    }

    int path[N], count = 0;

    for (int i = 4; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nRecommended Route: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%s", name[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Distance: %d km\n", cost[4]);

    return 0;
}


Q09.c  
#include <stdio.h>

#define AT_A 0
#define HOLDING 1
#define AT_LOADING 2
#define LOADED 3

int state[4] = {1,0,0,0};

int stack[100], top = -1;

void push(int x) {
    stack[++top] = x;
}

int pop() {
    return stack[top--];
}

int main() {
    int step = 1;

    // Positive numbers represent goals.
    // Negative numbers represent actions.

    push(LOADED);

    printf("Goal: Load package onto vehicle\n");
    printf("\nGenerated Plan:\n");

    while (top >= 0) {
        int item = pop();

        if (item >= 0) {
            if (state[item])
                continue;

            if (item == LOADED) {
                push(-3);
                push(AT_LOADING);
                push(HOLDING);
            }

            else if (item == AT_LOADING) {
                push(-2);
                push(HOLDING);
            }

            else if (item == HOLDING) {
                push(-1);
                push(AT_A);
            }

            else {
                printf("Goal cannot be achieved.");
                return 0;
            }
        }

        else if (item == -1) {
            if (!state[AT_A])
                return 1;

            printf("%d. Pick package from Storage A\n",
                   step++);

            state[HOLDING] = 1;
        }

        else if (item == -2) {
            if (!state[HOLDING])
                return 1;

            printf("%d. Move to loading area\n",
                   step++);

            state[AT_A] = 0;
            state[AT_LOADING] = 1;
        }

        else if (item == -3) {
            if (!state[HOLDING] || !state[AT_LOADING])
                return 1;

            printf("%d. Load package onto vehicle\n",
                   step++);

            state[HOLDING] = 0;
            state[LOADED] = 1;
        }
    }

    if (state[LOADED])
        printf("\nGoal Achieved Successfully!");

    return 0;
}


Q10.c  
#include <stdio.h>

#define N 4

int stack[20], top = -1;
int state[N] = {0,0,0,0};

char *goals[N] = {
    "Lights ON",
    "AC ON",
    "Door Unlocked",
    "Curtains Open"
};

char *actions[N] = {
    "Switch ON lights",
    "Switch ON air conditioning",
    "Unlock main door",
    "Open curtains"
};

void push(int x) {
    stack[++top] = x;
}

int pop() {
    return stack[top--];
}

int main() {
    int step = 1;

    // Push goals in reverse order
    for (int i = N-1; i >= 0; i--)
        push(i);

    printf("Smart Home Goal Stack Planning\n");
    printf("\nGenerated Plan:\n");

    while (top >= 0) {
        int item = pop();

        if (item >= 0) {
            if (!state[item]) {
                // Push corresponding action
                push(-(item+1));
            }
        }

        else {
            int action = -item-1;

            printf("%d. %s\n",
                   step++, actions[action]);

            state[action] = 1;
        }
    }

    printf("\nFinal State:\n");

    int success = 1;

    for (int i = 0; i < N; i++) {
        printf("%s: %s\n", goals[i],
               state[i] ? "Achieved" : "Pending");

        if (!state[i])
            success = 0;
    }

    if (success)
        printf("\nAll Goals Achieved Successfully!");

    return 0;
}


Q11.c  
#include <stdio.h>

#define N 4

int state[N] = {0};
int stack[50], top = -1;

char *actions[N] = {
    "Patient Registration",
    "Medical Examination",
    "Bed Allocation",
    "Admission Confirmation"
};

void push(int x) {
    stack[++top] = x;
}

int pop() {
    return stack[top--];
}

int main() {
    int step = 1;

    // Final goal: Admission confirmation
    push(3);

    printf("Hospital Goal Stack Planning\n");
    printf("\nGenerated Plan:\n");

    while (top >= 0) {
        int item = pop();

        if (item >= 0) {
            if (state[item])
                continue;

            // Push action
            push(-(item + 1));

            // Push prerequisite goal
            if (item > 0)
                push(item - 1);
        }

        else {
            int action = -item - 1;

            if (action > 0 && !state[action-1]) {
                printf("Precondition failed");
                return 1;
            }

            printf("%d. %s\n",
                   step++, actions[action]);

            state[action] = 1;
        }
    }

    if (state[3])
        printf("\nPatient Successfully Admitted!");

    return 0;
}


Q12.c   
#include <stdio.h>

#define N 5

char *tasks[N] = {
    "Venue Booking",
    "Speaker Confirmation",
    "Invitation Distribution",
    "Equipment Installation",
    "Final Event Preparation"
};

int graph[N][N] = {
    {0,0,1,1,0},
    {0,0,1,0,0},
    {0,0,0,0,1},
    {0,0,0,0,1},
    {0,0,0,0,0}
};

int main() {
    int indegree[N] = {0};
    int completed[N] = {0};
    int count = 0;

    // Calculate dependencies
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (graph[i][j])
                indegree[j]++;

    printf("Partial Order Planning\n");

    printf("\nOrdering Constraints:\n");

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (graph[i][j])
                printf("%s BEFORE %s\n",
                       tasks[i], tasks[j]);

    printf("\nExecution Plan:\n");

    while (count < N) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!completed[i] && indegree[i] == 0) {
                u = i;
                break;
            }
        }

        if (u == -1) {
            printf("No valid plan exists.");
            return 0;
        }

        completed[u] = 1;

        printf("%d. %s\n", ++count, tasks[u]);

        for (int j = 0; j < N; j++)
            if (graph[u][j])
                indegree[j]--;
    }

    printf("\nSymposium Planning Successful!");

    return 0;
}


Q13.c  
#include <stdio.h>

char board[9] = {
    ' ',' ',' ',
    ' ',' ',' ',
    ' ',' ',' '
};

void display() {
    printf("\n");

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ')
            printf(" %d ", i+1);
        else
            printf(" %c ", board[i]);

        if (i % 3 != 2)
            printf("|");

        else if (i != 8)
            printf("\n---+---+---\n");
    }

    printf("\n");
}

int win(char p) {
    int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},
        {0,3,6}, {1,4,7}, {2,5,8},
        {0,4,8}, {2,4,6}
    };

    for (int i = 0; i < 8; i++) {
        if (board[lines[i][0]] == p &&
            board[lines[i][1]] == p &&
            board[lines[i][2]] == p)
            return 1;
    }

    return 0;
}

int full() {
    for (int i = 0; i < 9; i++)
        if (board[i] == ' ')
            return 0;

    return 1;
}

int minimax(int isMax) {
    if (win('O'))
        return 10;

    if (win('X'))
        return -10;

    if (full())
        return 0;

    int best = isMax ? -100 : 100;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {

            board[i] = isMax ? 'O' : 'X';

            int score = minimax(!isMax);

            board[i] = ' ';

            if (isMax && score > best)
                best = score;

            if (!isMax && score < best)
                best = score;
        }
    }

    return best;
}

void aiMove() {
    int best = -100, move = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {

            board[i] = 'O';

            int score = minimax(0);

            board[i] = ' ';

            if (score > best) {
                best = score;
                move = i;
            }
        }
    }

    if (move != -1) {
        board[move] = 'O';
        printf("AI selected position %d\n", move+1);
    }
}

int main() {
    int pos;

    printf("Human: X | AI: O\n");

    while (1) {
        display();

        printf("Enter position (1-9): ");

        if (scanf("%d", &pos) != 1)
            return 0;

        pos--;

        if (pos < 0 || pos >= 9 ||
            board[pos] != ' ') {
            printf("Invalid move!\n");
            continue;
        }

        board[pos] = 'X';

        if (win('X')) {
            printf("Human Wins!\n");
            break;
        }

        if (full()) {
            printf("Draw!\n");
            break;
        }

        aiMove();

        if (win('O')) {
            printf("AI Wins!\n");
            break;
        }

        if (full()) {
            printf("Draw!\n");
            break;
        }
    }

    display();

    return 0;
}

Q14.c  
#include <stdio.h>

#define N 5
#define SLOTS 12

char *subjects[N] = {
    "AI", "CN", "DBMS", "OS", "ML"
};

int conflict[N][N] = {
    {0,1,1,0,1},
    {1,0,0,1,0},
    {1,0,0,1,0},
    {0,1,1,0,1},
    {1,0,0,1,0}
};

int schedule[N];

int safe(int subject, int slot) {
    for (int i = 0; i < subject; i++) {
        if (conflict[subject][i] &&
            schedule[i] == slot)
            return 0;
    }

    return 1;
}

int solve(int subject) {
    if (subject == N)
        return 1;

    for (int slot = 0; slot < SLOTS; slot++) {

        if (safe(subject, slot)) {

            schedule[subject] = slot;

            if (solve(subject + 1))
                return 1;

            schedule[subject] = -1;
        }
    }

    return 0;
}

int main() {
    for (int i = 0; i < N; i++)
        schedule[i] = -1;

    if (solve(0)) {
        printf("Conflict-Free Exam Timetable\n");
        printf("Subject\tDay\tSlot\n");

        for (int i = 0; i < N; i++) {
            printf("%s\t%d\t%d\n",
                   subjects[i],
                   schedule[i]/4 + 1,
                   schedule[i]%4 + 1);
        }
    }

    else {
        printf("No valid timetable exists.");
    }

    return 0;
}


Q15.c  
#include <stdio.h>

#define COURSES 6
#define ROOMS 5

int students[COURSES] = {
    30, 45, 25, 60, 35, 40
};

int capacity[ROOMS] = {
    30, 40, 50, 60, 70
};

int allocation[COURSES];
int used[ROOMS] = {0};

int solve(int course) {
    if (course == COURSES)
        return 1;

    for (int room = 0; room < ROOMS; room++) {

        if (!used[room] &&
            capacity[room] >= students[course]) {

            allocation[course] = room;
            used[room] = 1;

            if (solve(course + 1))
                return 1;

            used[room] = 0;
            allocation[course] = -1;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {
        printf("Classroom Allocation:\n");

        for (int i = 0; i < COURSES; i++) {
            printf("Course %d -> Room %d\n",
                   i+1, allocation[i]+1);
        }
    }

    else {
        printf("No valid classroom allocation.\n");

        printf("Reason: %d courses and only %d rooms.\n",
               COURSES, ROOMS);

        printf("Additional classroom or time slot required.");
    }

    return 0;
}


Q16.c  
#include <stdio.h>

#define N 6
#define SHIFTS 3

char *shift[SHIFTS] = {
    "Morning", "Afternoon", "Night"
};

int available[N][SHIFTS] = {
    {1,1,0},
    {1,0,1},
    {0,1,1},
    {1,1,0},
    {0,1,1},
    {1,0,1}
};

int minimum[SHIFTS] = {2,2,2};
int count[SHIFTS] = {0};
int assignment[N];

int solve(int employee) {
    if (employee == N) {

        for (int s = 0; s < SHIFTS; s++)
            if (count[s] < minimum[s])
                return 0;

        return 1;
    }

    for (int s = 0; s < SHIFTS; s++) {

        if (available[employee][s]) {

            assignment[employee] = s;
            count[s]++;

            if (solve(employee + 1))
                return 1;

            count[s]--;
            assignment[employee] = -1;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        printf("Valid Employee Schedule:\n");

        for (int i = 0; i < N; i++) {
            printf("Employee %d -> %s\n",
                   i+1, shift[assignment[i]]);
        }

        printf("\nShift Staffing:\n");

        for (int s = 0; s < SHIFTS; s++)
            printf("%s: %d employees\n",
                   shift[s], count[s]);
    }

    else {
        printf("No valid schedule exists.");
    }

    return 0;
}


Q17.c  
#include <stdio.h>

#define N 7
#define COLORS 4

int graph[N][N] = {
    {0,1,1,1,0,0,0},
    {1,0,1,0,1,0,0},
    {1,1,0,1,1,1,0},
    {1,0,1,0,0,1,0},
    {0,1,1,0,0,1,1},
    {0,0,1,1,1,0,1},
    {0,0,0,0,1,1,0}
};

int color[N] = {0};

char *names[] = {
    "None", "Red", "Green", "Blue", "Yellow"
};

int safe(int state, int c) {
    for (int i = 0; i < N; i++) {
        if (graph[state][i] && color[i] == c)
            return 0;
    }

    return 1;
}

int solve(int state) {
    if (state == N)
        return 1;

    for (int c = 1; c <= COLORS; c++) {

        if (safe(state, c)) {

            color[state] = c;

            if (solve(state + 1))
                return 1;

            color[state] = 0;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        printf("Valid Map Coloring:\n");

        for (int i = 0; i < N; i++)
            printf("State %c -> %s\n",
                   'A'+i, names[color[i]]);
    }

    else {
        printf("No valid coloring exists.");
    }

    return 0;
}


Q18.c  
#include <stdio.h>

#define F 3
#define C 4
#define MAX_HOURS 8

char *crew[C] = {
    "Pilot A", "Pilot B",
    "Cabin Crew A", "Cabin Crew B"
};

// 0 = Pilot, 1 = Cabin Crew
int role[C] = {0,0,1,1};

int start[F] = {8,10,14};
int end[F] = {12,14,18};

int available[C][F] = {
    {1,1,1},
    {1,1,0},
    {1,1,1},
    {0,1,1}
};

int pilot[F], cabin[F];
int hours[C] = {0};

int safe(int flight, int person, int requiredRole) {

    int duration = end[flight] - start[flight];

    if (role[person] != requiredRole)
        return 0;

    if (!available[person][flight])
        return 0;

    if (hours[person] + duration > MAX_HOURS)
        return 0;

    for (int i = 0; i < flight; i++) {

        if (pilot[i] == person || cabin[i] == person) {

            if (start[flight] < end[i] &&
                start[i] < end[flight])
                return 0;
        }
    }

    return 1;
}

int solve(int flight) {
    if (flight == F)
        return 1;

    int duration = end[flight] - start[flight];

    for (int p = 0; p < C; p++) {

        if (!safe(flight, p, 0))
            continue;

        for (int c = 0; c < C; c++) {

            if (!safe(flight, c, 1))
                continue;

            pilot[flight] = p;
            cabin[flight] = c;

            hours[p] += duration;
            hours[c] += duration;

            if (solve(flight + 1))
                return 1;

            hours[p] -= duration;
            hours[c] -= duration;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        printf("Valid Airline Crew Assignment:\n");

        for (int i = 0; i < F; i++) {

            printf("\nFlight %d (%d:00-%d:00)\n",
                   i+1, start[i], end[i]);

            printf("Pilot: %s\n", crew[pilot[i]]);
            printf("Cabin Crew: %s\n", crew[cabin[i]]);
        }

        printf("\nTotal Duty Hours:\n");

        for (int i = 0; i < C; i++)
            printf("%s: %d hours\n", crew[i], hours[i]);
    }

    else {
        printf("No valid crew assignment.");
    }

    return 0;
}
 

Q19.c  
#include <stdio.h>

#define N 6
#define LIMIT 20

int machine[N] = {0,1,1,2,0,2};
int duration[N] = {3,2,2,4,2,3};

// Previous operation of the same job
int previous[N] = {-1,0,-1,2,-1,4};

int start[N];

int safe(int op, int time) {

    // Check operation precedence
    if (previous[op] != -1) {

        int p = previous[op];

        if (time < start[p] + duration[p])
            return 0;
    }

    // Check machine overlap
    for (int i = 0; i < op; i++) {

        if (machine[i] == machine[op]) {

            if (time < start[i] + duration[i] &&
                start[i] < time + duration[op])
                return 0;
        }
    }

    return 1;
}

int solve(int op) {
    if (op == N)
        return 1;

    for (int t = 0; t + duration[op] <= LIMIT; t++) {

        if (safe(op, t)) {

            start[op] = t;

            if (solve(op + 1))
                return 1;

            start[op] = -1;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        int makespan = 0;

        printf("Valid Job Schedule:\n");
        printf("Job\tOp\tMachine\tStart\tEnd\n");

        for (int i = 0; i < N; i++) {

            int finish = start[i] + duration[i];

            printf("%d\t%d\t%d\t%d\t%d\n",
                   i/2+1, i%2+1, machine[i]+1,
                   start[i], finish);

            if (finish > makespan)
                makespan = finish;
        }

        printf("\nTotal Completion Time: %d\n",
               makespan);
    }

    else {
        printf("No valid job schedule.");
    }

    return 0;
}


Q20.c  
#include <stdio.h>

#define V 5
#define N 10
#define T 10

int capacity[V] = {10,12,15,10,20};

int demand[N] = {
    4,5,3,6,2,4,7,3,5,6
};

int vehicleStart[V] = {0,0,2,4,0};
int vehicleEnd[V] = {5,8,10,10,10};

int earliest[N] = {0,0,1,2,4,3,5,2,6,7};
int latest[N] = {3,4,5,6,8,7,9,6,9,9};

int load[V] = {0};
int busy[V][T] = {0};

int assignment[N];
int deliveryTime[N];

int solve(int location) {
    if (location == N)
        return 1;

    for (int v = 0; v < V; v++) {

        if (load[v] + demand[location] > capacity[v])
            continue;

        for (int t = earliest[location];
             t <= latest[location]; t++) {

            if (t < vehicleStart[v] ||
                t >= vehicleEnd[v] ||
                busy[v][t])
                continue;

            assignment[location] = v;
            deliveryTime[location] = t;

            load[v] += demand[location];
            busy[v][t] = 1;

            if (solve(location + 1))
                return 1;

            load[v] -= demand[location];
            busy[v][t] = 0;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        printf("Valid Delivery Assignment:\n");

        printf("Location\tVehicle\tDemand\tTime\n");

        for (int i = 0; i < N; i++) {
            printf("%d\t\t%d\t%d\t%d\n",
                   i+1, assignment[i]+1,
                   demand[i], deliveryTime[i]);
        }

        printf("\nVehicle Capacity Utilization:\n");

        for (int v = 0; v < V; v++) {
            printf("Vehicle %d: %d/%d\n",
                   v+1, load[v], capacity[v]);
        }
    }

    else {
        printf("No valid delivery assignment.");
    }

    return 0;
}


Q21.c  
#include <stdio.h>

#define STUDENTS 6
#define PROJECTS 3

// Skill values:
// Programming = 1, Design = 2, Database = 4

int skills[STUDENTS] = {1,2,4,1,2,4};
int required[PROJECTS] = {3,5,6};

int used[STUDENTS] = {0};
int group[PROJECTS][2];

int solve(int project) {
    if (project == PROJECTS)
        return 1;

    for (int i = 0; i < STUDENTS; i++) {
        for (int j = i+1; j < STUDENTS; j++) {

            if (used[i] || used[j])
                continue;

            int combined = skills[i] | skills[j];

            if ((combined & required[project])
                 != required[project])
                continue;

            group[project][0] = i;
            group[project][1] = j;

            used[i] = used[j] = 1;

            if (solve(project+1))
                return 1;

            used[i] = used[j] = 0;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {
        printf("Valid Project Allocation:\n");

        for (int i = 0; i < PROJECTS; i++) {
            printf("Project %d: Student %d and Student %d\n",
                   i+1, group[i][0]+1, group[i][1]+1);
        }
    }
    else {
        printf("No valid allocation exists.\n");
    }

    return 0;
}


Q22.c   
#include <stdio.h>
#include <stdlib.h>

#define N 4

int queen[N];

int safe(int row, int col) {
    for (int i = 0; i < row; i++) {

        if (queen[i] == col ||
            abs(queen[i]-col) == abs(i-row))
            return 0;
    }

    return 1;
}

int solve(int row) {
    if (row == N)
        return 1;

    for (int col = 0; col < N; col++) {

        if (safe(row, col)) {

            queen[row] = col;

            if (solve(row+1))
                return 1;

            queen[row] = -1;
        }
    }

    return 0;
}

int main() {
    if (solve(0)) {

        printf("N-Queens Solution:\n\n");

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {

                if (queen[i] == j)
                    printf("Q ");
                else
                    printf(". ");
            }

            printf("\n");
        }
    }
    else {
        printf("No solution exists.");
    }

    return 0;
}


Q23.c  
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define POP 30
#define GEN 100

int x[11] = {0,2,5,7,3,8,9,4,6,1,10};
int y[11] = {0,3,1,5,8,2,7,4,9,6,3};

int pop[POP][N], next[POP][N];
int best[N], bestCost = 99999;
int initialCost = 0;

int distance(int a, int b) {
    return abs(x[a]-x[b]) + abs(y[a]-y[b]);
}

int fitness(int route[]) {
    int cost = distance(0, route[0]);

    for (int i = 0; i < N-1; i++)
        cost += distance(route[i], route[i+1]);

    cost += distance(route[N-1], 0);

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

void crossover(int a[], int b[], int child[]) {
    int used[N+1] = {0};
    int cut = 1 + rand()%(N-1);

    for (int i = 0; i < cut; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    int k = cut;

    for (int i = 0; i < N; i++) {
        if (!used[b[i]])
            child[k++] = b[i];
    }
}

int main() {
    srand(42);

    // Generate random population
    for (int p = 0; p < POP; p++) {

        for (int i = 0; i < N; i++)
            pop[p][i] = i+1;

        for (int i = N-1; i > 0; i--)
            swap(&pop[p][i], &pop[p][rand()%(i+1)]);
    }

    printf("Genetic Algorithm - Delivery Route\n");

    printf("\nFitness Improvement Graph:\n");
    printf("Each * represents 1 unit of distance saved\n\n");

    for (int gen = 0; gen <= GEN; gen++) {

        // Evaluate fitness
        for (int p = 0; p < POP; p++) {

            int cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        // Record initial best distance
        if (gen == 0)
            initialCost = bestCost;

        // Plot fitness improvement
        if (gen%10 == 0) {

            printf("Generation %3d: Distance=%3d | ",
                   gen, bestCost);

            int improvement = initialCost-bestCost;

            for (int i = 0; i < improvement; i++)
                printf("*");

            printf("\n");
        }

        if (gen == GEN)
            break;

        // Elitism
        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            // Selection
            int a = selectParent();
            int b = selectParent();

            // Crossover
            crossover(pop[a], pop[b], next[p]);

            // Mutation
            if (rand()%100 < 30)
                swap(&next[p][rand()%N],
                     &next[p][rand()%N]);
        }

        // Update population
        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("\nBest Delivery Route:\n");
    printf("Warehouse -> ");

    for (int i = 0; i < N; i++)
        printf("%d -> ", best[i]);

    printf("Warehouse\n");

    printf("\nInitial Distance: %d\n", initialCost);
    printf("Optimized Distance: %d\n", bestCost);
    printf("Distance Saved: %d\n", initialCost-bestCost);

    printf("Percentage Improvement: %.2f%%\n",
           100.0*(initialCost-bestCost)/initialCost);

    return 0;
}

Q24.c   
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define POP 30
#define GEN 100

int skill[N] = {8,3,7,5,9,4,6,2};
int requirement[N] = {5,8,2,9,4,7,3,6};

int pop[POP][N], next[POP][N];
int best[N], bestScore = -1;

int fitness(int a[]) {
    int score = 0;

    for (int i = 0; i < N; i++)
        score += 10 - abs(skill[i]-requirement[a[i]]);

    return score;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) > fitness(pop[b]) ? a : b;
}

void crossover(int a[], int b[], int child[]) {
    int used[N] = {0};
    int cut = 1 + rand()%(N-1);

    for (int i = 0; i < cut; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    int k = cut;

    for (int i = 0; i < N; i++)
        if (!used[b[i]])
            child[k++] = b[i];
}

int main() {
    srand(42);

    for (int p = 0; p < POP; p++) {

        for (int i = 0; i < N; i++)
            pop[p][i] = i;

        for (int i = N-1; i > 0; i--)
            swap(&pop[p][i], &pop[p][rand()%(i+1)]);
    }

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            int score = fitness(pop[p]);

            if (score > bestScore) {
                bestScore = score;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            crossover(pop[selectParent()],
                      pop[selectParent()], next[p]);

            if (rand()%100 < 30)
                swap(&next[p][rand()%N],
                     &next[p][rand()%N]);
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("Optimized Employee-Task Assignment:\n");

    for (int i = 0; i < N; i++) {

        printf("Employee %d (Skill %d) -> Task %d (Required %d)\n",
               i+1, skill[i], best[i]+1,
               requirement[best[i]]);
    }

    printf("\nProductivity Score: %d/80\n", bestScore);

    return 0;
}


Q25.c  
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define POP 40
#define GEN 150
#define SLOTS 15

int pop[POP][N], next[POP][N];
int best[N], bestCost = 99999;

int conflict[N][N];

char *subject[N] = {
    "AI","CN","DBMS","OS","ML",
    "Maths","Java","Python","SE","DS"
};

int countConflicts(int a[]) {
    int count = 0;

    for (int i = 0; i < N; i++)
        for (int j = i+1; j < N; j++)
            if (conflict[i][j] && a[i] == a[j])
                count++;

    return count;
}

int fitness(int a[]) {
    int day[5] = {0};

    for (int i = 0; i < N; i++)
        day[a[i]/3]++;

    int cost = 100 * countConflicts(a);

    for (int d = 0; d < 5; d++)
        cost += abs(day[d]-2);

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    // Sample student conflicts
    for (int i = 0; i < N; i++) {
        for (int j = i+1; j < N; j++) {

            if ((i+j)%3 == 0 || j == i+1)
                conflict[i][j] = conflict[j][i] = 1;
        }
    }

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%SLOTS;

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            int cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (bestCost == 0 || gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            // Single-point crossover
            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            // Mutation
            if (rand()%100 < 30)
                next[p][rand()%N] = rand()%SLOTS;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("Optimized Examination Timetable\n");
    printf("Subject\tDay\tSlot\n");

    for (int i = 0; i < N; i++) {

        printf("%s\t%d\t%d\n",
               subject[i],
               best[i]/3+1,
               best[i]%3+1);
    }

    printf("\nConflicts: %d\n", countConflicts(best));
    printf("Fitness Cost: %d\n", bestCost);

    return 0;
}


Q26.c  
#include <stdio.h>
#include <stdlib.h>

#define N 30
#define V 10
#define POP 50
#define GEN 300

int pop[POP][N], next[POP][N];
int best[N], bestCost = 999999;

int demand[N], energy[N];
int capacity[V], battery[V], rate[V];

int fitness(int a[]) {
    int load[V] = {0};
    int usedEnergy[V] = {0};
    int cost = 0;

    for (int i = 0; i < N; i++) {

        int v = a[i];

        load[v] += demand[i];
        usedEnergy[v] += energy[i]*rate[v];
    }

    for (int v = 0; v < V; v++) {

        cost += usedEnergy[v];

        if (load[v] > capacity[v])
            cost += 1000*(load[v]-capacity[v]);

        if (usedEnergy[v] > battery[v])
            cost += 1000*(usedEnergy[v]-battery[v]);
    }

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        demand[i] = 1+i%4;
        energy[i] = 2+i%5;
    }

    for (int v = 0; v < V; v++) {
        capacity[v] = 12;
        battery[v] = 50;
        rate[v] = 1+v%3;
    }

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%V;

    // Start with one feasible balanced solution
    for (int i = 0; i < N; i++)
        pop[0][i] = i%V;

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            int cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 50)
                next[p][rand()%N] = rand()%V;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    int total = 0, valid = 1;

    printf("Optimized EV Delivery Routes:\n");

    for (int v = 0; v < V; v++) {

        int load = 0, e = 0;

        printf("\nVehicle %d: Depot ", v+1);

        for (int i = 0; i < N; i++) {

            if (best[i] == v) {

                printf("-> C%d ", i+1);

                load += demand[i];
                e += energy[i]*rate[v];
            }
        }

        printf("-> Depot");

        printf("\nLoad: %d/%d", load, capacity[v]);
        printf("\nEnergy: %d/%d\n", e, battery[v]);

        if (load > capacity[v] || e > battery[v])
            valid = 0;

        total += e;
    }

    printf("\nTotal Energy: %d units\n", total);
    printf("Constraints: %s\n",
           valid ? "Satisfied" : "Violated");

    return 0;
}


Q27.c   
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 3
#define POP 30
#define GEN 100

int duration[N][M] = {
    {3,4,2},
    {2,5,3},
    {4,2,5},
    {3,3,4},
    {5,2,3}
};

int pop[POP][N], next[POP][N];
int best[N], bestCost = 99999;

int fitness(int a[]) {
    int machine[M] = {0};

    for (int i = 0; i < N; i++) {

        int product = a[i];
        int finish = 0;

        for (int m = 0; m < M; m++) {

            int start = machine[m] > finish ?
                        machine[m] : finish;

            finish = start + duration[product][m];

            machine[m] = finish;
        }
    }

    return machine[M-1];
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

void crossover(int a[], int b[], int child[]) {
    int used[N] = {0};
    int cut = 1+rand()%(N-1);

    for (int i = 0; i < cut; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    int k = cut;

    for (int i = 0; i < N; i++)
        if (!used[b[i]])
            child[k++] = b[i];
}

int main() {
    srand(42);

    for (int p = 0; p < POP; p++) {

        for (int i = 0; i < N; i++)
            pop[p][i] = i;

        for (int i = N-1; i > 0; i--)
            swap(&pop[p][i], &pop[p][rand()%(i+1)]);
    }

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            int cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            crossover(pop[selectParent()],
                      pop[selectParent()], next[p]);

            if (rand()%100 < 30)
                swap(&next[p][rand()%N],
                     &next[p][rand()%N]);
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("Optimized Product Sequence: ");

    for (int i = 0; i < N; i++)
        printf("P%d ", best[i]+1);

    printf("\n\nProduction Schedule:\n");
    printf("Product\tMachine\tStart\tEnd\n");

    int machine[M] = {0};

    for (int i = 0; i < N; i++) {

        int product = best[i];
        int finish = 0;

        for (int m = 0; m < M; m++) {

            int start = machine[m] > finish ?
                        machine[m] : finish;

            finish = start + duration[product][m];
            machine[m] = finish;

            printf("P%d\tM%d\t%d\t%d\n",
                   product+1, m+1, start, finish);
        }
    }

    printf("\nBest Makespan: %d units\n", bestCost);

    return 0;
}


Q28.c   
#include <stdio.h>
#include <stdlib.h>

#define N 20
#define V 10
#define POP 40
#define GEN 200

int cpu[N], memory[N];

int pop[POP][N], next[POP][N];
int best[N], initial[N];
int bestCost = 999999;

int fitness(int a[]) {
    int c[V] = {0}, m[V] = {0};
    int totalC = 0, totalM = 0;
    int cost = 0;

    for (int i = 0; i < N; i++) {

        c[a[i]] += cpu[i];
        m[a[i]] += memory[i];

        totalC += cpu[i];
        totalM += memory[i];
    }

    for (int v = 0; v < V; v++) {

        // Load imbalance
        cost += abs(c[v]-totalC/V);
        cost += abs(m[v]-totalM/V);

        // Capacity = 100 units
        if (c[v] > 100)
            cost += 100*(c[v]-100);

        if (m[v] > 100)
            cost += 100*(m[v]-100);
    }

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

void display(int a[]) {
    int c[V] = {0}, m[V] = {0};

    for (int i = 0; i < N; i++) {
        c[a[i]] += cpu[i];
        m[a[i]] += memory[i];
    }

    printf("VM\tCPU Usage\tMemory Usage\n");

    for (int v = 0; v < V; v++)
        printf("%d\t%d%%\t\t%d%%\n",
               v+1, c[v], m[v]);

    printf("Imbalance/Penalty Cost: %d\n", fitness(a));
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        cpu[i] = 10+rand()%31;
        memory[i] = 10+rand()%31;
    }

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%V;

    copy(initial, pop[0]);

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            int cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 40)
                next[p][rand()%N] = rand()%V;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("Before Optimization:\n");
    display(initial);

    printf("\nAfter Optimization:\n");
    display(best);

    printf("\nOptimized Task Allocation:\n");

    for (int i = 0; i < N; i++)
        printf("Task %d -> VM %d\n", i+1, best[i]+1);

    return 0;
}


Q29.c

#include <stdio.h>
#include <stdlib.h>

#define N 4
#define POP 30
#define GEN 150

int traffic[N] = {100,60,80,40};

int pop[POP][N], next[POP][N];
int best[N];

double bestCost = 999999;

double waitingTime(int a[]) {
    double wait = 0;
    int totalTraffic = 0;

    for (int i = 0; i < N; i++) {

        double red = 120-a[i];

        wait += traffic[i]*red*red/(2.0*120);
        totalTraffic += traffic[i];
    }

    return wait/totalTraffic;
}

double fitness(int a[]) {
    int total = 0;

    for (int i = 0; i < N; i++)
        total += a[i];

    double cost = waitingTime(a);

    if (total > 120)
        cost += 100*(total-120);

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    int initial[N] = {30,30,30,30};

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = 10+rand()%51;

    copy(pop[0], initial);

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            double cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 40)
                next[p][rand()%N] = 10+rand()%51;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("Traffic Signal Optimization\n");

    printf("Signal\tInitial\tOptimized\n");

    int total = 0;

    for (int i = 0; i < N; i++) {
        printf("%d\t%d sec\t%d sec\n",
               i+1, initial[i], best[i]);

        total += best[i];
    }

    printf("\nInitial Average Wait: %.2f sec\n",
           waitingTime(initial));

    printf("Optimized Average Wait: %.2f sec\n",
           waitingTime(best));

    printf("Total Green Time: %d seconds\n", total);

    return 0;
}


Q30.c

#include <stdio.h>
#include <stdlib.h>

#define N 5
#define POP 40
#define GEN 200
#define DEMAND 300

int minimum[N] = {10,20,15,10,20};
int maximum[N] = {100,80,90,70,100};

double rate[N] = {5.0,7.0,4.0,8.0,6.0};

int pop[POP][N], next[POP][N];
int best[N];

double bestCost = 999999;

double fitness(int a[]) {
    double cost = 0;

    for (int i = 0; i < N; i++)
        cost += rate[i]*a[i];

    return cost;
}

void repair(int a[]) {
    int total = 0;

    for (int i = 0; i < N; i++) {

        if (a[i] < minimum[i])
            a[i] = minimum[i];

        if (a[i] > maximum[i])
            a[i] = maximum[i];

        total += a[i];
    }

    while (total < DEMAND) {

        int i = rand()%N;

        if (a[i] < maximum[i]) {
            a[i]++;
            total++;
        }
    }

    while (total > DEMAND) {

        int i = rand()%N;

        if (a[i] > minimum[i]) {
            a[i]--;
            total--;
        }
    }
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    for (int p = 0; p < POP; p++) {

        for (int i = 0; i < N; i++)
            pop[p][i] = minimum[i] +
                rand()%(maximum[i]-minimum[i]+1);

        repair(pop[p]);
    }

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            double cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best, pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 50) {

                int i = rand()%N;

                next[p][i] += rand()%21-10;
            }

            repair(next[p]);
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    int total = 0;

    printf("Optimized Power Generation Schedule:\n");

    printf("Generator\tPower\tCost\n");

    for (int i = 0; i < N; i++) {

        printf("G%d\t\t%d MW\t%.2f\n",
               i+1, best[i], rate[i]*best[i]);

        total += best[i];
    }

    printf("\nRequired Demand: %d MW\n", DEMAND);
    printf("Total Generation: %d MW\n", total);
    printf("Best Generation Cost: %.2f\n", bestCost);

    return 0;
}
