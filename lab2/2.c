
#include <stdio.h>
#include <string.h>

#define MAX 200
#define MAX_NAME 8
#define MAX_EDGES (MAX * (MAX - 1) / 2)

int graph[MAX][MAX];
char vertices[MAX][MAX_NAME];
int n, m;

int used[MAX];
int hamilton[MAX];

void addEdge(int a, int b)
{
    if (a >= 0 && a < n && b >= 0 && b < n &&
        a != b && !graph[a][b])
    {
        graph[a][b] = 1;
        graph[b][a] = 1;
        m++;
    }
}

int findVertex(const char *name)
{
    for (int i = 0; i < n; i++)
        if (strcmp(vertices[i], name) == 0)
            return i;

    return -1;
}

void clearGraph()
{
    memset(graph, 0, sizeof(graph));
    memset(vertices, 0, sizeof(vertices));
    memset(used, 0, sizeof(used));

    n = 0;
    m = 0;
}

void setLetterVertices(const char *names)
{
    clearGraph();

    n = strlen(names);

    for (int i = 0; i < n; i++)
    {
        vertices[i][0] = names[i];
        vertices[i][1] = '\0';
    }
}

void setNumberedVertices(int count)
{
    clearGraph();

    n = count;

    for (int i = 0; i < n; i++)
        snprintf(vertices[i], MAX_NAME, "%d", i + 1);
}

void printGraph()
{
    printf("\nVertices: ");

    for (int i = 0; i < n; i++)
        printf("%s ", vertices[i]);

    printf("\nNumber of vertices: %d", n);
    printf("\nNumber of edges: %d\n", m);

    if (m <= 300)
    {
        printf("\nEdges:\n");

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (graph[i][j])
                    printf("(%s, %s)\n",
                           vertices[i], vertices[j]);
    }
    else
    {
        printf("\nEdge list omitted (too many edges).\n");
    }

    printf("\nVertex degrees:\n");

    for (int i = 0; i < n; i++)
    {
        int degree = 0;

        for (int j = 0; j < n; j++)
            degree += graph[i][j];

        printf("%s: %d\n", vertices[i], degree);
    }
}

void dfs(int v, int visited[])
{
    visited[v] = 1;

    for (int i = 0; i < n; i++)
        if (graph[v][i] && !visited[i])
            dfs(i, visited);
}

int hasEulerCycle()
{
    int visited[MAX] = {0};
    int start = -1;

    if (m == 0)
        return 0;

    for (int i = 0; i < n; i++)
    {
        int degree = 0;

        for (int j = 0; j < n; j++)
            degree += graph[i][j];

        if (degree % 2 != 0)
            return 0;

        if (degree > 0 && start == -1)
            start = i;
    }

    dfs(start, visited);

    for (int i = 0; i < n; i++)
    {
        int degree = 0;

        for (int j = 0; j < n; j++)
            degree += graph[i][j];

        if (degree > 0 && !visited[i])
            return 0;
    }

    return 1;
}

void eulerCycle()
{
    int temp[MAX][MAX];
    int stack[MAX_EDGES + 1];
    int path[MAX_EDGES + 1];

    int top = 0;
    int count = 0;
    int start = 0;

    for (int i = 0; i < n; i++)
    {
        int degree = 0;

        for (int j = 0; j < n; j++)
            degree += graph[i][j];

        if (degree > 0)
        {
            start = i;
            break;
        }
    }

    memcpy(temp, graph, sizeof(graph));

    stack[top++] = start;

    while (top > 0)
    {
        int v = stack[top - 1];
        int u;

        for (u = 0; u < n; u++)
            if (temp[v][u])
                break;

        if (u < n)
        {
            temp[v][u] = 0;
            temp[u][v] = 0;

            stack[top++] = u;
        }
        else
        {
            path[count++] = v;
            top--;
        }
    }

    printf("Euler cycle:\n");

    for (int i = count - 1; i >= 0; i--)
        printf("%s ", vertices[path[i]]);

    printf("\n");
}

int findHamilton(int pos)
{
    if (pos == n)
        return graph[hamilton[n - 1]][hamilton[0]];

    int v = hamilton[pos - 1];

    for (int u = 0; u < n; u++)
    {
        if (graph[v][u] && !used[u])
        {
            used[u] = 1;
            hamilton[pos] = u;

            if (findHamilton(pos + 1))
                return 1;

            used[u] = 0;
        }
    }

    return 0;
}

void hamiltonCycle()
{
    memset(used, 0, sizeof(used));

    for (int i = 0; i < n; i++)
    {
        int degree = 0;

        for (int j = 0; j < n; j++)
            degree += graph[i][j];

        if (degree < 2)
        {
            printf("Hamilton cycle does not exist.\n");
            return;
        }
    }

    hamilton[0] = 0;
    used[0] = 1;

    if (findHamilton(1))
    {
        printf("Hamilton cycle:\n");

        for (int i = 0; i < n; i++)
            printf("%s ", vertices[hamilton[i]]);

        printf("%s\n", vertices[hamilton[0]]);
    }
    else
    {
        printf("Hamilton cycle does not exist.\n");
    }
}

void runTests()
{
    printGraph();

    if (hasEulerCycle())
    {
        printf("\nEuler cycle exists.\n");
        eulerCycle();
    }
    else
    {
        printf("\nEuler cycle does not exist.\n");
    }

    printf("\n");

    hamiltonCycle();

    printf("\n");
}

void loadGraph(const char *names,
               const char *edges[], int count)
{
    setLetterVertices(names);

    for (int i = 0; i < count; i++)
    {
        char a[2] = {edges[i][0], '\0'};
        char b[2] = {edges[i][1], '\0'};

        int x = findVertex(a);
        int y = findVertex(b);

        if (x >= 0 && y >= 0)
            addEdge(x, y);
    }
}

void selectTest(int choice)
{
    static const char *e1[] = {
        "ac", "ad", "bc", "bd",
        "cd", "ce", "de"};

    static const char *e2[] = {
        "ab", "ac", "ae", "bd", "be",
        "ce", "cf", "fe", "fg", "tg"};

    static const char *e3[] = {
        "ab", "ac", "ad", "bc", "bd",
        "cd"};

    static const char *e4[] = {
        "ab", "bc", "cd", "de", "ea"};

    static const char *e5[] = {
        "ab", "ac", "ad", "ae"};

    static const char *e6[] = {
        "ab", "bc", "cd", "de"};

    static const char *e7[] = {
        "ab", "bc", "cd", "da", "ac"};

    static const char *e8[] = {
        "ab", "bc", "ca", "cd"};

    static const char *e9[] = {
        "ab", "bc", "ca", "ad", "de", "ea"};

    static const char *e10[] = {
        "ab", "ac", "ad", "ae",
        "bc", "bd", "be",
        "cd", "ce", "de"};

    switch (choice)
    {
    case 1:
        printf("\nTest 1: Graph G1\n");
        loadGraph("abcde", e1, 7);
        break;

    case 2:
        printf("\nTest 2: Graph G2\n");
        loadGraph("abcdefgt", e2, 10);
        break;

    case 3:
        printf("\nTest 3: Complete graph K4\n");
        loadGraph("abcd", e3, 6);
        break;

    case 4:
        printf("\nTest 4: Ring graph\n");
        loadGraph("abcde", e4, 5);
        break;

    case 5:
        printf("\nTest 5: Star graph\n");
        loadGraph("abcde", e5, 4);
        break;

    case 6:
        printf("\nTest 6: Chain graph\n");
        loadGraph("abcde", e6, 4);
        break;

    case 7:
        printf("\nTest 7: Square with diagonal\n");
        loadGraph("abcd", e7, 5);
        break;

    case 8:
        printf("\nTest 8: Triangle with pendant vertex\n");
        loadGraph("abcd", e8, 4);
        break;

    case 9:
        printf("\nTest 9: Two triangles with common vertex\n");
        loadGraph("abcde", e9, 6);
        break;

    case 10:
        printf("\nTest 10: Complete graph K5\n");
        loadGraph("abcde", e10, 10);
        break;

    case 11:
        printf("\nTest 11: Complete graph K6\n");
        setLetterVertices("abcdef");

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                addEdge(i, j);
        break;

    case 12:
        printf("\nTest 12: Cycle C10\n");
        setLetterVertices("abcdefghij");

        for (int i = 0; i < n; i++)
            addEdge(i, (i + 1) % n);
        break;

    case 13:
        printf("\nTest 13: Complete bipartite graph K5,5\n");
        setLetterVertices("abcdefghij");

        for (int i = 0; i < 5; i++)
            for (int j = 5; j < 10; j++)
                addEdge(i, j);
        break;

    case 14:
        printf("\nTest 14: Cycle C20\n");
        setLetterVertices("abcdefghijklmnopqrst");

        for (int i = 0; i < n; i++)
            addEdge(i, (i + 1) % n);
        break;

    case 15:
        printf("\nTest 15: Complete graph K20\n");
        setLetterVertices("abcdefghijklmnopqrst");

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                addEdge(i, j);
        break;

    case 16:
        printf("\nTest 16: Chain with 50 vertices\n");
        setNumberedVertices(50);

        for (int i = 0; i < n - 1; i++)
            addEdge(i, i + 1);
        break;

    case 17:
        printf("\nTest 17: Cycle C50\n");
        setNumberedVertices(50);

        for (int i = 0; i < n; i++)
            addEdge(i, (i + 1) % n);
        break;

    case 18:
        printf("\nTest 18: Cycle C100\n");
        setNumberedVertices(100);

        for (int i = 0; i < n; i++)
            addEdge(i, (i + 1) % n);
        break;

    case 19:
        printf("\nTest 19: Complete bipartite graph K100,100\n");
        setNumberedVertices(200);

        for (int i = 0; i < 100; i++)
            for (int j = 100; j < 200; j++)
                addEdge(i, j);
        break;

    case 20:
        printf("\nTest 20: Complete graph K200\n");
        setNumberedVertices(200);

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                addEdge(i, j);
        break;
    }
}

void manualInput()
{
    clearGraph();

    printf("\nEnter number of vertices (3-%d): ", MAX);

    if (scanf("%d", &n) != 1)
    {
        clearGraph();
        return;
    }

    if (n < 3 || n > MAX)
    {
        printf("Invalid number of vertices!\n");
        clearGraph();
        return;
    }

    printf("Enter vertex names (up to 7 characters):\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%7s", vertices[i]);

        for (int j = 0; j < i; j++)
        {
            if (strcmp(vertices[i], vertices[j]) == 0)
            {
                printf("Duplicate vertex!\n");
                clearGraph();
                return;
            }
        }
    }

    printf("Enter number of edges: ");

    if (scanf("%d", &m) != 1)
    {
        clearGraph();
        return;
    }

    if (m < 0 || m > n * (n - 1) / 2)
    {
        printf("Invalid number of edges!\n");
        clearGraph();
        return;
    }

    int edgeCount = m;
    m = 0;

    printf("Enter edges (two vertex names):\n");

    for (int i = 0; i < edgeCount; i++)
    {
        char a[MAX_NAME], b[MAX_NAME];

        scanf("%7s %7s", a, b);

        int x = findVertex(a);
        int y = findVertex(b);

        if (x == -1 || y == -1 || x == y ||
            graph[x][y])
        {
            printf("Invalid edge!\n");
            clearGraph();
            return;
        }

        addEdge(x, y);
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n========== GRAPH MENU ==========\n");

        printf("1-10. Basic tests\n");
        printf("11. Complete graph K6\n");
        printf("12. Cycle C10\n");
        printf("13. Complete bipartite graph K5,5\n");
        printf("14. Cycle C20\n");
        printf("15. Complete graph K20\n");
        printf("16. Chain with 50 vertices\n");
        printf("17. Cycle C50\n");
        printf("18. Cycle C100\n");
        printf("19. Complete bipartite graph K100,100\n");
        printf("20. Complete graph K200\n");
        printf("21. Enter your own graph\n");
        printf("0. Exit\n");

        printf("================================\n");
        printf("Select test: ");

        if (scanf("%d", &choice) != 1)
            return 1;

        if (choice >= 1 && choice <= 20)
        {
            selectTest(choice);
            runTests();
        }
        else if (choice == 21)
        {
            manualInput();

            if (n > 0)
                runTests();
        }
        else if (choice != 0)
        {
            printf("Invalid menu item!\n");
        }

    } while (choice != 0);

    printf("\nProgram finished.\n");

    return 0;
}
