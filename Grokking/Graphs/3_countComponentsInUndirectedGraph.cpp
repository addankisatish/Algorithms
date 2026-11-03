// Run DFS/BFS from every unvisited node.

#include <iostream>
#include <vector>
using namespace std;

void dfs(int node,
         const vector<vector<int>>& graph,
         vector<bool>& visited)
{
    visited[node] = true;

    for (int neighbor : graph[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, graph, visited);
        }
    }
}

int countComponents(int n, const vector<vector<int>>& edges)
{
    vector<vector<int>> graph(n);

    for (const auto& edge : edges) {
        int u = edge[0];
        int v = edge[1];

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector<bool> visited(n, false);

    int components = 0;

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            ++components;
            dfs(i, graph, visited);
        }
    }

    return components;
}

int main()
{
    int n = 5;

    vector<vector<int>> edges = {
        {0, 1},
        {2, 3}
    };

    cout << countComponents(n, edges) << '\n';

    return 0;
}