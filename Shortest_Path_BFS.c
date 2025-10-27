#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX 100

int graph[MAX][MAX];
bool visited[MAX];
int parent[MAX]; 
int n;            

// BFS function for finding shortest path from start to end
void BFS(int start, int end)
{
    int queue[MAX];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;
    parent[start] = -1;  

    while (front < rear)
     {
        int current = queue[front++];

        if (current == end)
            break;

        for (int i = 0; i < n; i++) 
        {
            if (graph[current][i] && !visited[i]) 
            {
                visited[i] = true;
                queue[rear++] = i;
                parent[i] = current; 
            }
        }
    }

    // Printing shortest path
    if (!visited[end])
     {
        printf("No path exists from %d to %d\n", start, end);
        return;
    }

    int path[MAX];
    int count = 0;
    int temp = end;

    while (temp != -1) 
    {
        path[count++] = temp;
        temp = parent[temp];
    }

    printf("Shortest path from %d to %d: ", start, end);
    for (int i = count - 1; i >= 0; i--) 
    {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

int main() 
{
    int edges;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) 
    {
        printf("Invalid number of vertices! Must be between 1 and %d.\n", MAX);
        return 1;
    }

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    // Initialize graph
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = 0;

    printf("Enter edges (u v) for an undirected graph:\n");
    for (int i = 0; i < edges; i++) 
    {
        int u, v;
        while (1)
         {
            scanf("%d %d", &u, &v);
            if (u >= 0 && u < n && v >= 0 && v < n) 
            {
                graph[u][v] = 1;
                graph[v][u] = 1;  
                break;  
            } else 
            {
                printf("Invalid edge! Enter vertices between 0 and %d: ", n-1);
            }
        }
    }

  
    for (int i = 0; i < n; i++) visited[i] = false;

    int start, end;
    while (1) 
    {
        printf("Enter start and end vertices: ");
        scanf("%d %d", &start, &end);
        if (start >= 0 && start < n && end >= 0 && end < n) break;
        printf("Invalid vertices! Enter values between 0 and %d.\n", n-1);
    }

    BFS(start, end);

    return 0;
}
