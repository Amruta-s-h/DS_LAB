#include <stdio.h>

int graph[20][20], visited[20], queue[20];
int n, front = -1, rear = -1;

void bfs(int start)
{
    int i;

    visited[start] = 1;
    queue[++rear] = start;

    while (front != rear)
    {
        start = queue[++front];
        printf("%d ", start);

        for (i = 0; i < n; i++)
        {
            if (graph[start][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
}

int main()
{
    int i, j, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    printf("BFS Traversal: ");
    bfs(start);

    return 0;
}
