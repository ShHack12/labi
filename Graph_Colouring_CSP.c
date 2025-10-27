#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX 20
#define MAX_COLOR_NAME 20
int V, E;                
int graph[MAX][MAX];     
char colorNames[MAX][MAX_COLOR_NAME]; 
int MAX_COLORS;        

// Function to print the solution
void printSolution(int color[]) {
    printf("\nVertex\tColor\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t%s\n", i, colorNames[color[i] - 1]);
    }
}

bool isSafe(int v, int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false; 
        }
    }
    return true;
}

bool graphColoringUtil(int color[], int v) {
    if (v == V) {
        return true; 
    }

    for (int c = 1; c <= MAX_COLORS; c++) {
        if (isSafe(v, color, c)) {
            color[v] = c;

            if (graphColoringUtil(color, v + 1))
                return true;

            color[v] = 0; // backtrack
        }
    }
    return false;
}
void graphColoring() {
    int color[MAX] = {0};

    if (!graphColoringUtil(color, 0)) {
        printf("\nNot enough colors available to color this graph.\n");
        return;
    }

    printSolution(color);
}

int main() {
    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    // Initializing adjacency matrix
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }

    printf("Enter the edges (u v):\n");
    for (int i = 0; i < E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1; 
    }

    printf("Enter number of available colors: ");
    scanf("%d", &MAX_COLORS);

    printf("Enter color names:\n");
    for (int i = 0; i < MAX_COLORS; i++) {
        scanf("%s", colorNames[i]);
    }

    graphColoring();

    return 0;
}

