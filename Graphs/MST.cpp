/*


1. Prim's Algorithm
Definition: Prim's algorithm is a greedy algorithm used to find the Minimum Spanning Tree (MST) of a connected, undirected, weighted graph.


Working:
1. First, select any one vertex as the starting vertex. Usually, we select vertex 0.
2. Mark the starting vertex as visited.
3. Find all edges connecting the visited vertices to the unvisited vertices.
4. Among these edges, select the edge having the minimum weight.
5. Add the selected edge to the Minimum Spanning Tree.
6. Mark the newly connected vertex as visited.
7. Again, find the minimum-weight edge connecting a visited vertex to an unvisited vertex.
8. Repeat this process until all vertices are visited.
9. Since an MST contains exactly V-1 edges, stop after selecting V-1 edges.
10. Add the weights of all selected edges to obtain the minimum cost.


*/



#include <iostream>
using namespace std;

#define MAX 20
#define INF 9999

int cost[MAX][MAX];
int visited[MAX];
int v;

void readGraph()
{
    int e, a, b, w;

    cin >> v >> e;

    for(int i = 0; i < v; i++)
    {
        for(int j = 0; j < v; j++)
            cost[i][j] = INF;
    }

    for(int i = 0; i < v; i++)
        cost[i][i] = 0;

    for(int i = 0; i < e; i++)
    {
        cin >> a >> b >> w;

        cost[a][b] = w;
        cost[b][a] = w;
    }
}

void prim()
{
    int minCost = 0;

    for(int i = 0; i < v; i++)
        visited[i] = 0;

    visited[0] = 1;

    for(int count = 0; count < v-1; count++)
    {
        int min = INF;
        int a = -1, b = -1;

        for(int i = 0; i < v; i++)
        {
            if(visited[i] == 1)
            {
                for(int j = 0; j < v; j++)
                {
                    if(!visited[j] && cost[i][j] < min)
                    {
                        min = cost[i][j];
                        a = i;
                        b = j;
                    }
                }
            }
        }

        if(a == -1)
        {
            cout << "MST not possible";
            return;
        }

        cout << a << " - " << b << " : " << min << endl;

        visited[b] = 1;
        minCost += min;
    }

    cout << "Minimum cost = " << minCost;
}

int main()
{
    readGraph();
    prim();

    return 0;
}


/*

2. Kruskal's Algorithm
Definition: Kruskal's algorithm is a greedy algorithm used to find the Minimum Spanning Tree (MST) of a 
connected, undirected, weighted graph by selecting edges in increasing order of their weights without forming cycles.

Working:
1. First, list all the edges of the given graph along with their weights.
2. Sort all the edges in ascending order of their weights (smallest to largest).
3. Initially, consider every vertex as a separate component.
4. Select the edge having the smallest weight.
5. Check whether the selected edge forms a cycle:
   - If it does not form a cycle, include the edge in the MST.
   - If it forms a cycle, reject the edge.
6. Move to the next smallest-weight edge.
7. Repeat the process of selecting edges and checking for cycles.
8. Continue until V-1 edges have been selected.
9. Add the weights of all selected edges to obtain the minimum cost.


  */
  

#include <iostream>
using namespace std;

#define MAX 100

int u[MAX], w[MAX], wt[MAX], parent[MAX];
int v, e;

void readGraph()
{
    cin >> v >> e;

    for(int i = 0; i < e; i++)
        cin >> u[i] >> w[i] >> wt[i];
}

void sortEdges()
{
    for(int i = 0; i < e-1; i++)
    {
        for(int j = 0; j < e-i-1; j++)
        {
            if(wt[j] > wt[j+1])
            {
                swap(wt[j], wt[j+1]);
                swap(u[j], u[j+1]);
                swap(w[j], w[j+1]);
            }
        }
    }
}

int findParent(int x)
{
    while(parent[x] != x)
        x = parent[x];

    return x;
}

void kruskal()
{
    int minCost = 0;
    int count = 0;

    for(int i = 0; i < v; i++)
        parent[i] = i;

    sortEdges();

    for(int i = 0; i < e; i++)
    {
        int a = findParent(u[i]);
        int b = findParent(w[i]);

        if(a != b)
        {
            cout << u[i] << " - " << w[i]
                 << " : " << wt[i] << endl;

            parent[a] = b;

            minCost += wt[i];
            count++;

            if(count == v-1)
                break;
        }
    }

    if(count == v-1)
        cout << "Minimum cost = " << minCost;
    else
        cout << "MST not possible";
}

int main()
{
    readGraph();
    kruskal();

    return 0;
}





