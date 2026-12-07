/* Graph ADT using Adjacency Matrix
   Directed / Undirected, Weighted / Unweighted */
#include <stdio.h>
#include <stdlib.h>

#define MAX 20
#define NO_EDGE 0  /* 0 means "no edge" in the matrix */

typedef struct {
    int n;  /* current number of vertices */
    int directed;  /* 1 = directed,  0 = undirected */
    int weighted;  /* 1 = weighted,  0 = unweighted */
    int adj[MAX][MAX];  /* adjacency matrix */
} Graph;

/* ---------- helpers ---------- */
int readInt(const char *msg) {
    int x;
    printf("%s", msg);
    while (scanf("%d", &x) != 1) {
        while (getchar() != '\n');  /* clear bad input */
        printf("Invalid input. %s", msg);
    }
    return x;
}

int validVertex(Graph *g, int v) {
    return v >= 0 && v < g->n;
}

/* ---------- ADT operations ---------- */
void initGraph(Graph *g, int directed, int weighted) {
    g->n = 0;
    int i,j;
    g->directed = directed;
    g->weighted = weighted;
    for ( i = 0; i < MAX; i++)
        for ( j = 0; j < MAX; j++)
            g->adj[i][j] = NO_EDGE;
}

void insertVertex(Graph *g) {
    if (g->n >= MAX) {
        printf("Graph is full (max %d vertices).\n", MAX);
        return;
    }
    printf("Vertex %d added.\n", g->n);
    g->n++;  /* new row/col already zeroed */
}

void insertEdge(Graph *g, int u, int v, int w) {
    if (!validVertex(g, u) || !validVertex(g, v)) {
        printf("Invalid vertex.\n");
        return;
    }
    if (u == v) {
        printf("Self-loops not allowed.\n");
        return;
    }
    if (g->adj[u][v] != NO_EDGE) {
        printf("Edge already exists.\n");
        return;
    }
    if (!g->weighted) w = 1;
    g->adj[u][v] = w;
    if (!g->directed) g->adj[v][u] = w;  /* symmetric for undirected */
    printf("Edge %d %s %d inserted.\n", u, g->directed ? "->" : "--", v);
}

void removeEdge(Graph *g, int u, int v) {
    if (!validVertex(g, u) || !validVertex(g, v)) {
        printf("Invalid vertex.\n");
        return;
    }
    if (g->adj[u][v] == NO_EDGE) {
        printf("Edge does not exist.\n");
        return;
    }
    g->adj[u][v] = NO_EDGE;
    if (!g->directed) g->adj[v][u] = NO_EDGE;
    printf("Edge removed.\n");
}

void printMatrix(Graph *g) {
    int i,j;
    if (g->n == 0) {
        printf("Graph is empty.\n");
        return;
    }
    printf("\nAdjacency Matrix:\n     ");
    for ( j = 0; j < g->n; j++) printf("%4d", j);
    printf("\n     ");
    for ( j = 0; j < g->n; j++) printf("----");
    printf("\n");
    for ( i = 0; i < g->n; i++) {
        printf("%3d |", i);
        for ( j = 0; j < g->n; j++) printf("%4d", g->adj[i][j]);
        printf("\n");
    }
}

void printList(Graph *g) {
    int i,j;
    if (g->n == 0) {
        printf("Graph is empty.\n");
        return;
    }
    printf("\nAdjacency List:\n");
    for ( i = 0; i < g->n; i++) {
        printf("%3d : ", i);
        int first = 1;
        for ( j = 0; j < g->n; j++) {
            if (g->adj[i][j] != NO_EDGE) {
                if (!first) printf(" -> ");
                if (g->weighted) printf("%d(w=%d)", j, g->adj[i][j]);
                else             printf("%d", j);
                first = 0;
            }
        }
        if (first) printf("(none)");
        printf("\n");
    }
}

void printDegrees(Graph *g) {
    int i,j;
    if (g->n == 0) {
        printf("Graph is empty.\n");
        return;
    }
    printf("\nVertex Degrees:\n");
    if (g->directed) {
        printf("+--------+-----------+------------+\n");
        printf("| Vertex | In-degree | Out-degree |\n");
        printf("+--------+-----------+------------+\n");
        for ( i = 0; i < g->n; i++) {
            int in = 0, out = 0;
            for ( j = 0; j < g->n; j++) {
                if (g->adj[i][j] != NO_EDGE) out++;  /* row    = outgoing */
                if (g->adj[j][i] != NO_EDGE) in++;  /* column = incoming */
            }
            printf("| %6d | %9d | %10d |\n", i, in, out);
        }
        printf("+--------+-----------+------------+\n");
    } else {
        printf("+--------+--------+\n");
        printf("| Vertex | Degree |\n");
        printf("+--------+--------+\n");
        for ( i = 0; i < g->n; i++) {
            int d = 0;
            for ( j = 0; j < g->n; j++)
                if (g->adj[i][j] != NO_EDGE) d++;
            printf("| %6d | %6d |\n", i, d);
        }
        printf("+--------+--------+\n");
    }
}

/* ---------- menu / main ---------- */
void menu(void) {
    printf("\n========== GRAPH MENU ==========\n");
    printf("1. Insert vertex\n");
    printf("2. Insert edge\n");
    printf("3. Remove edge\n");
    printf("4. Print adjacency matrix\n");
    printf("5. Print adjacency list\n");
    printf("6. Compute degree of each vertex\n");
    printf("0. Exit\n");
}

int main(void) {
    Graph g;
    int directed, weighted;

    do directed = readInt("Graph type  (1 = Directed, 0 = Undirected): ");
    while (directed != 0 && directed != 1);
    do weighted = readInt("Edge type   (1 = Weighted, 0 = Unweighted): ");
    while (weighted != 0 && weighted != 1);

    initGraph(&g, directed, weighted);
    printf("\nCreated a %s, %s graph.\n",
           directed ? "directed" : "undirected",
           weighted ? "weighted" : "unweighted");

    int choice;
    do {
        menu();
        choice = readInt("Choice: ");
        switch (choice) {
        case 1: insertVertex(&g); break;
        case 2: {
            int u = readInt("From vertex: ");
            int v = readInt("To vertex  : ");
            int w = 1;
            if (g.weighted) {
                do w = readInt("Weight (non-zero): ");
                while (w == 0);
            }
            insertEdge(&g, u, v, w);
            break;
        }
        case 3: {
            int u = readInt("From vertex: ");
            int v = readInt("To vertex  : ");
            removeEdge(&g, u, v);
            break;
        }
        case 4: printMatrix(&g);  break;
        case 5: printList(&g);    break;
        case 6: printDegrees(&g); break;
        case 0: printf("Goodbye!\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}

