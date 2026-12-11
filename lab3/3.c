
#include <stdio.h>
#include <stdlib.h>

#define MAX 200
#define INF 4000000000000000000LL

typedef long long ll;

ll graph[MAX][MAX];
ll dist[MAX][MAX];

int nextVertex[MAX][MAX];
int used[MAX];
int prevVertex[MAX];

int n;
int directed;
int negativeEdge;

// Initialize graph
void initGraph(int vertices, int isDirected)
{
    n = vertices;
    directed = isDirected;
    negativeEdge = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }
}

// Add edge
void addEdge(int a, int b, ll weight)
{
    a--;
    b--;

    if (weight < 0)
        negativeEdge = 1;

    if (weight < graph[a][b])
        graph[a][b] = weight;

    if (!directed && weight < graph[b][a])
        graph[b][a] = weight;
}

// Display graph
void printGraph()
{
    printf("\nWeight matrix:\n\n");

    printf("     ");
    for (int i = 0; i < n; i++)
        printf("%5d", i + 1);

    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("%4d ", i + 1);

        for (int j = 0; j < n; j++)
        {
            if (graph[i][j] == INF)
                printf("%5s", "-");
            else
                printf("%5lld", graph[i][j]);
        }

        printf("\n");
    }
}

// Display shortest path
void printDijkstraPath(int vertex)
{
    int path[MAX];
    int count = 0;
    int current = vertex;

    while (current != -1 && count < MAX)
    {
        path[count++] = current;
        current = prevVertex[current];
    }

    for (int i = count - 1; i >= 0; i--)
    {
        printf("x%d", path[i] + 1);

        if (i > 0)
            printf(" -> ");
    }
}

// Dijkstra's algorithm
void dijkstra(int start)
{
    ll distance[MAX];

    for (int i = 0; i < n; i++)
    {
        distance[i] = INF;
        used[i] = 0;
        prevVertex[i] = -1;
    }

    distance[start] = 0;

    for (int step = 0; step < n; step++)
    {
        int v = -1;

        // Find the unvisited vertex
        // with the minimum distance
        for (int i = 0; i < n; i++)
        {
            if (!used[i] &&
                (v == -1 || distance[i] < distance[v]))
            {
                v = i;
            }
        }

        if (v == -1 || distance[v] == INF)
            break;

        used[v] = 1;

        // Check all adjacent vertices
        for (int u = 0; u < n; u++)
        {
            if (graph[v][u] != INF &&
                distance[v] + graph[v][u] < distance[u])
            {
                distance[u] = distance[v] + graph[v][u];
                prevVertex[u] = v;
            }
        }
    }

    printf("\n========== DIJKSTRA'S ALGORITHM ==========\n");
    printf("Starting vertex: x%d\n\n", start + 1);

    for (int i = 0; i < n; i++)
    {
        printf("To x%d: ", i + 1);

        if (distance[i] == INF)
        {
            printf("no path exists\n");
        }
        else
        {
            printf("distance = %lld; path: ", distance[i]);
            printDijkstraPath(i);
            printf("\n");
        }
    }
}

// Floyd-Warshall algorithm
void floydWarshall(int start)
{
    // Copy the original weight matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            dist[i][j] = graph[i][j];

            if (graph[i][j] != INF && i != j)
                nextVertex[i][j] = j;
            else
                nextVertex[i][j] = -1;
        }

        nextVertex[i][i] = i;
    }

    // Main three nested loops
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (dist[i][k] == INF || dist[k][j] == INF)
                    continue;

                if (dist[i][k] + dist[k][j] < dist[i][j])
                {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nextVertex[i][j] = nextVertex[i][k];
                }
            }
        }
    }

    printf("\n======= FLOYD-WARSHALL ALGORITHM =======\n");
    printf("Starting vertex: x%d\n\n", start + 1);

    // Check for negative cycles
    for (int i = 0; i < n; i++)
    {
        if (dist[i][i] < 0)
        {
            printf("Negative cycle detected!\n");
            printf("Shortest paths are undefined.\n");
            return;
        }
    }

    // Display shortest paths from start
    for (int i = 0; i < n; i++)
    {
        printf("To x%d: ", i + 1);

        if (dist[start][i] == INF)
        {
            printf("no path exists\n");
            continue;
        }

        printf("distance = %lld; path: ", dist[start][i]);

        int current = start;
        printf("x%d", current + 1);

        int count = 0;

        while (current != i && count < n)
        {
            current = nextVertex[current][i];

            if (current == -1)
                break;

            printf(" -> x%d", current + 1);
            count++;
        }

        printf("\n");
    }
}

// Generate test cases
void generateTest(int test)
{
    switch (test)
    {
    // 1. Original variant
    case 1:
        initGraph(6, 0);

        addEdge(1, 2, 4);
        addEdge(1, 4, 3);
        addEdge(2, 3, 6);
        addEdge(2, 4, 5);
        addEdge(3, 4, 4);
        addEdge(3, 5, 7);
        addEdge(3, 6, 8);
        addEdge(4, 5, 5);
        addEdge(5, 6, 6);
        break;

    // 2. Linear graph
    case 2:
        initGraph(6, 0);

        for (int i = 1; i < 6; i++)
            addEdge(i, i + 1, i + 2);
        break;

    // 3. Star graph
    case 3:
        initGraph(8, 0);

        for (int i = 2; i <= 8; i++)
            addEdge(1, i, i + 1);
        break;

    // 4. Cyclic graph
    case 4:
        initGraph(8, 0);

        for (int i = 1; i < 8; i++)
            addEdge(i, i + 1, 2);

        addEdge(8, 1, 5);
        break;

    // 5. Disconnected graph
    case 5:
        initGraph(8, 0);

        addEdge(1, 2, 3);
        addEdge(2, 3, 4);
        addEdge(3, 4, 2);
        addEdge(5, 6, 5);
        addEdge(6, 7, 3);
        break;

    // 6. Graph with isolated vertices
    case 6:
        initGraph(7, 0);

        addEdge(1, 2, 5);
        addEdge(2, 3, 3);
        addEdge(3, 4, 2);
        break;

    // 7. Zero-weight edges
    case 7:
        initGraph(6, 0);

        addEdge(1, 2, 0);
        addEdge(2, 3, 0);
        addEdge(3, 4, 5);
        addEdge(4, 5, 0);
        addEdge(5, 6, 2);
        addEdge(1, 6, 15);
        break;

    // 8. Multiple shortest paths
    case 8:
        initGraph(6, 0);

        addEdge(1, 2, 2);
        addEdge(1, 3, 2);
        addEdge(2, 4, 3);
        addEdge(3, 4, 3);
        addEdge(4, 5, 2);
        addEdge(5, 6, 1);
        addEdge(2, 3, 4);
        break;

    // 9. Complete graph
    case 9:
        initGraph(10, 0);

        for (int i = 1; i <= 10; i++)
        {
            for (int j = i + 1; j <= 10; j++)
                addEdge(i, j, (i + j) % 9 + 1);
        }
        break;

    // 10. Sparse graph
    case 10:
        initGraph(20, 0);

        for (int i = 1; i < 20; i++)
            addEdge(i, i + 1, i % 7 + 1);

        for (int i = 1; i <= 15; i += 3)
            addEdge(i, i + 4, 5);
        break;

    // 11. Dense graph
    case 11:
        initGraph(30, 0);

        for (int i = 1; i <= 30; i++)
        {
            for (int j = i + 1; j <= 30; j++)
            {
                if ((i + j) % 3 != 0)
                    addEdge(i, j, (i * j) % 15 + 1);
            }
        }
        break;

    // 12. Directed graph with a negative edge
    case 12:
        initGraph(6, 1);

        addEdge(1, 2, 4);
        addEdge(1, 3, 5);
        addEdge(2, 3, -2);
        addEdge(3, 4, 3);
        addEdge(2, 5, 6);
        addEdge(4, 5, 2);
        addEdge(5, 6, 1);
        break;

    // 13. Directed graph
    case 13:
        initGraph(6, 1);

        addEdge(1, 2, 5);
        addEdge(1, 3, 2);
        addEdge(2, 4, 3);
        addEdge(3, 4, 6);
        addEdge(4, 5, 2);
        addEdge(5, 6, 4);
        addEdge(3, 6, 15);
        break;

    // 14. Large edge weights
    case 14:
        initGraph(6, 0);

        addEdge(1, 2, 100000);
        addEdge(2, 3, 200000);
        addEdge(3, 4, 300000);
        addEdge(4, 5, 400000);
        addEdge(5, 6, 500000);
        addEdge(1, 6, 2000000);
        break;

    // 15. Single vertex
    case 15:
        initGraph(1, 0);
        break;

    // 16. Two vertices
    case 16:
        initGraph(2, 0);

        addEdge(1, 2, 10);
        break;

    // 17. Multiple connected components
    case 17:
        initGraph(10, 0);

        addEdge(1, 2, 2);
        addEdge(2, 3, 3);
        addEdge(3, 1, 4);

        addEdge(4, 5, 1);
        addEdge(5, 6, 2);
        addEdge(6, 7, 3);

        addEdge(8, 9, 5);
        addEdge(9, 10, 2);
        break;

    // 18. Graph with 100 vertices
    case 18:
        initGraph(100, 0);

        for (int i = 1; i < 100; i++)
            addEdge(i, i + 1, 1);

        for (int i = 1; i <= 90; i += 5)
            addEdge(i, i + 5, 2);
        break;

    // 19. Large dense graph
    case 19:
        initGraph(50, 0);

        for (int i = 1; i <= 50; i++)
        {
            for (int j = i + 1; j <= 50; j++)
                addEdge(i, j, (i + j) % 20 + 1);
        }
        break;

    // 20. Maximum number of vertices
    case 20:
        initGraph(200, 0);

        for (int i = 1; i < 200; i++)
            addEdge(i, i + 1, 1);

        for (int i = 1; i <= 190; i += 10)
            addEdge(i, i + 10, 3);

        for (int i = 1; i <= 180; i += 20)
            addEdge(i, i + 20, 5);
        break;
    }
}

void menu()
{
    printf("\n====================================\n");
    printf("         SHORTEST PATHS\n");
    printf("====================================\n");

    printf("\nSelect a test:\n");

    printf(" 1. Original variant (6 vertices)\n");
    printf(" 2. Linear graph\n");
    printf(" 3. Star graph\n");
    printf(" 4. Cyclic graph\n");
    printf(" 5. Disconnected graph\n");
    printf(" 6. Graph with isolated vertices\n");
    printf(" 7. Zero-weight edges\n");
    printf(" 8. Multiple shortest paths\n");
    printf(" 9. Complete graph (10 vertices)\n");
    printf("10. Sparse graph (20 vertices)\n");
    printf("11. Dense graph (30 vertices)\n");
    printf("12. Negative edge (Floyd-Warshall)\n");
    printf("13. Directed graph\n");
    printf("14. Large edge weights\n");
    printf("15. Single vertex\n");
    printf("16. Two vertices\n");
    printf("17. Multiple connected components\n");
    printf("18. Graph (100 vertices)\n");
    printf("19. Dense graph (50 vertices)\n");
    printf("20. Maximum graph (200 vertices)\n");

    printf("\n0. Exit\n");
    printf("\nYour choice: ");
}

int main()
{
    int choice;

    while (1)
    {
        menu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Input error!\n");
            return 1;
        }

        if (choice == 0)
        {
            printf("\nProgram terminated.\n");
            break;
        }

        if (choice < 1 || choice > 20)
        {
            printf("\nInvalid test number!\n");
            continue;
        }

        generateTest(choice);

        printf("\nSelected test: %d\n", choice);
        printf("Number of vertices: %d\n", n);
        printf("Graph type: %s\n",
               directed ? "directed" : "undirected");

        printGraph();

        if (negativeEdge)
        {
            printf("\nNegative edge weights detected.\n");
            printf("Dijkstra's algorithm cannot be used.\n");
        }
        else
        {
            dijkstra(0);
        }

        floydWarshall(0);

        printf("\n====================================\n");
        printf("Test %d completed.\n", choice);
        printf("====================================\n");
    }

    return 0;
}
