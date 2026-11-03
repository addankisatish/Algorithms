#include <iostream>
#include <vector>
using namespace std;

bool dfs(int node,
         int parent,
         const vector<vector<int>>& graph,
         vector<bool>& visited)
{
    visited[node] = true;

    for (int neighbor : graph[node]) {

        // If neighbor has not been visited,
        // continue DFS.
        if (!visited[neighbor]) {

            if (dfs(neighbor, node, graph, visited))
                return true;
        }

        // Neighbor was already visited.
        // If it is not the parent, we found a cycle.
        else if (neighbor != parent) {
            return true;
        }
    }

    return false;
}

bool hasCycle(const vector<vector<int>>& graph)
{
    int n = graph.size();

    vector<bool> visited(n, false);

    // Important for disconnected graphs.
    for (int i = 0; i < n; ++i) {

        if (!visited[i]) {

            if (dfs(i, -1, graph, visited))
                return true;
        }
    }

    return false;
}

int main()
{
    /*
            0 ----- 1
            |       |
            |       |
            3 ----- 2

        Cycle:
        0 -> 1 -> 2 -> 3 -> 0
    */

    int n = 4;

    vector<vector<int>> graph(n);

    graph[0].push_back(1);
    graph[1].push_back(0);

    graph[1].push_back(2);
    graph[2].push_back(1);

    graph[2].push_back(3);
    graph[3].push_back(2);

    graph[3].push_back(0);
    graph[0].push_back(3);

    if (hasCycle(graph))
        cout << "Graph contains a cycle\n";
    else
        cout << "Graph does not contain a cycle\n";

    return 0;
}