/*
There are two ways to traverse a graph:
1. Breadth First Search (BFS)
2. Depth First Search (DFS)





1.Breadth First Search (BFS):
In BFS, we start from a source vertex and explore all its neighbors before moving to the next level neighbors.
It uses a queue data structure to keep track of the vertices to be explored.
It is similar to level order traversal of a tree.

1. Initialize queue
2. Insert starting vertex
3. Mark starting vertex visited
4. Repeat:
      Pop vertex
      Visit its neighbours
      Insert unvisited neighbours
5. Stop when queue is empty

*/

void BFS_List(NODE *adj[], int visited[], int start)
{
    Q q;
    NODE *temp;
    int val;

    init(&q);

    insert(&q, start);
    visited[start] = 1;

    while(!isempty(q))
    {
        pop(&q, &val);

        cout << "V" << val << " ";

        temp = adj[val];

        while(temp != NULL)
        {
            if(visited[temp->vertex] == 0)
            {
                visited[temp->vertex] = 1;
                insert(&q, temp->vertex);
            }

            temp = temp->next;
        }
    }
}

// Function call in main : 
int visited[MAX] = {0};

cout << "BFS: ";
BFS_List(adj, visited, start);



void BFS_Matrix(int adj[][MAX], int visited[], int n, int start)
{
    Q q;
    int val, i;

    init(&q);

    insert(&q, start);
    visited[start] = 1;

    while(!isempty(q))
    {
        pop(&q, &val);

        cout << "V" << val << " ";

        for(i = 0; i < n; i++)
        {
            if(adj[val][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                insert(&q, i);
            }
        }
    }
}

// Function call in main : 

int visited[MAX] = {0};

cout << "BFS: ";
BFS_Matrix(adj, visited, n, start);

/*
2.Depth First Search (DFS):
In DFS, we start from a source vertex and explore as far as possible along each branch before backtracking.
It uses recursion.

DFS = Depth First Search
DFS visits a graph by going as deep as possible first, then coming back and taking the next path.
Think:
BFS → go level by level
DFS → go deep, then come back


1. Start at a vertex
2. Mark it visited
3. Print it
4. Go to an unvisited neighbour
5. Repeat
6. When no unvisited neighbour exists, return back

*/

void DFS_List(NODE *adj[], int visited[], int vertex)
{
    NODE *temp;

    visited[vertex] = 1;

    cout << "V" << vertex << " ";

    temp = adj[vertex];

    while(temp != NULL)
    {
        if(visited[temp->vertex] == 0)
        {
            DFS_List(adj, visited, temp->vertex);
        }

        temp = temp->next;
    }
}

// Function call in main : 
for(i = 0; i < n; i++)
{
    visited[i] = 0;
}

cout << "\nDFS: ";
DFS_List(adj, visited, start);



#void DFS_Matrix(int adj[][MAX], int visited[], int n, int vertex)
{
    int i;

    visited[vertex] = 1;

    cout << "V" << vertex << " ";

    for(i = 0; i < n; i++)
    {
        if(adj[vertex][i] == 1 && visited[i] == 0)
        {
            DFS_Matrix(adj, visited, n, i);
        }
    }
}

// Function call in main : 

for(i = 0; i < n; i++)
{
    visited[i] = 0;
}

cout << "\nDFS: ";
DFS_Matrix(adj, visited, n, start);


/*

              V0
             /  \
           V1    V2
          /  \     \
        V3   V4     V5
             |
            V6


BFS Traversal: V0 V2 V1 V5 V4 V3 V6
DFS Traversal: V0 V2 V5 V1 V4 V6 V3


1. Breadth First Search (BFS)
BFS using Adjacency List
1. Initialize all vertices as unvisited.
2. Insert the starting vertex into the queue.
3. Mark the starting vertex as visited.
4. Repeat while the queue is not empty:
   - Remove a vertex from the queue.
   - Visit (print) the removed vertex.
   - Traverse its adjacency linked list.
   - For every unvisited adjacent vertex:
     - Mark it as visited.
     - Insert it into the queue.
5. Stop when the queue becomes empty.


BFS using Adjacency Matrix
1. Initialize all vertices as unvisited.
2. Insert the starting vertex into the queue.
3. Mark the starting vertex as visited.
4. Repeat while the queue is not empty:
   - Remove a vertex from the queue.
   - Visit (print) the removed vertex.
   - Check every column in the current vertex's row of the adjacency matrix.
   - If adj[vertex][i] == 1 and vertex i is unvisited:
     - Mark vertex i as visited.
     - Insert vertex i into the queue.
5. Stop when the queue becomes empty.




DFS using Adjacency List (Recursive)
1. Start from the given vertex.
2. Mark the current vertex as visited.
3. Visit (print) the current vertex.
4. Traverse its adjacency linked list.
5. For every unvisited adjacent vertex:
   - Recursively call DFS for that vertex.
6. If no unvisited adjacent vertex exists, backtrack.
7. Continue until all reachable vertices are visited.


DFS using Adjacency Matrix (Recursive)
1. Start from the given vertex.
2. Mark the current vertex as visited.
3. Visit (print) the current vertex.
4. Check every column in the current vertex's row of the adjacency matrix.
5. If adj[vertex][i] == 1 and vertex i is unvisited:
   - Recursively call DFS for vertex i.
6. If no unvisited adjacent vertex exists, backtrack.
7. Continue until all reachable vertices are visited.


*/

