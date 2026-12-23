#include<iostream>
using namespace std;
/*
spanning tree & minimum spanning tree: https://www.geeksforgeeks.org/dsa/spanning-tree/

DFS (Depth First Search - works with stacks LIFO): is a traversal approach in which the traverse begins 
at the root node and proceeds through the nodes as far as possible until we reach the node with no unvisited 
nearby nodes.
- property: all vertices reachable from the start vertex (including the start vertex) are visited.
- time complexity (including dfs for spanning tree):
    + adjacent matrix: O(n²)
    + adjacent list: O(n+e) (e: #edges)

- check if graph is connected: connected if all n vertices are visited
- builds the tree sub-tree by sub-tree.
- more suitable when there are solutions away from source.
- application: acyclic graphs and finding strongly connected components etc.
- pseudocode:
dfs(v) {
    mark v as searched
    for (unmarked neighbour of v) {
        dfs(neighbour)
    }
}
*/
#include <iostream>
#include <vector>
using namespace std;

void dfsRec(vector<vector<int>> &adj, 
vector<bool> &visited, int s, vector<int> &res) {

    visited[s] = true;

    res.push_back(s);

    // Recursively visit all adjacent vertices
    // that are not visited yet
    for (int i : adj[s])
        if (visited[i] == false)
            dfsRec(adj, visited, i, res);
}

vector<int> dfs(vector<vector<int>> &adj) {
    vector<bool> visited(adj.size(), false);
    vector<int> res;
    dfsRec(adj, visited, 0, res);
    return res;
}

void addEdge(vector<vector<int>>& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

/*
- BFS (Breadth First Search - works with queues for finding the shortest path): is a traversal approach in 
which we first walk through all nodes on the same level before moving on to the next level.  
- builds the tree level by level.
- more suitable for searching vertices closer to the given source.
- application: bipartite graphs, shortest paths, etc. If weight of every edge is same, then BFS gives 
shortest path from source to every other vertex.
- pseudocode:

*/
#include <queue>
#include <vector>
using namespace std;

vector<int> bfs(vector<vector<int>> &adj) {
    vector<bool> visited(adj.size(), false);
    vector<int> res;
    queue<int> q;

    visited[0] = true;
    q.push(0);

    while (!q.empty()) {
        int s = q.front();
        q.pop();
        res.push_back(s);

        for (int i : adj[s]) {
            if (!visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }

    return res;
}


int main() {
    int V = 5;
    vector<vector<int>> adj(V);
    
    // creating adjacency list
    addEdge(adj, 1, 2);
    addEdge(adj, 1, 0);
    addEdge(adj, 2, 0);
    addEdge(adj, 2, 3);
    addEdge(adj, 2, 4);
    
    // Perform DFS starting from the source vertex 0
    vector<int> res = dfs(adj); 

    for (int i = 0; i < V; i++)
        cout << res[i] << " ";

    vector<int> bfsRes = bfs(adj);
    
    cout << "\nBFS: ";
    for (int i = 0; i < V; i++)
        cout << bfsRes[i] << " ";
}