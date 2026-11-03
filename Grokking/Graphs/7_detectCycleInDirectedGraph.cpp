/**********
Intuition and logic

In an undirected graph, we detected a cycle using:

visited neighbor != parent

But that logic does not work for directed graphs.

Why? Because direction matters.

Suppose:

0 → 1
0 → 2
1 → 2

When DFS reaches 2 through 1, node 2 may already have been visited through another path.

That alone does not mean there is a cycle.

We need to know something more specific:

Did we reach a node that is currently part of the DFS path we are exploring?

That is the key idea.

Three states

For every node, maintain one of three states:

0 = unvisited
1 = currently being explored
2 = completely processed

The critical rule is:

If DFS encounters a neighbor whose state is 1, we found a cycle.

Why?

Because that node is already somewhere above us in the current recursion chain.

**********/

#include <iostream>
#include <vector>
using namespace std;

bool dfs(int node,
         const vector<vector<int>>& graph,
         vector<int>& state)
{
    // Node is currently in the DFS recursion path.
    state[node] = 1;

    for (int neighbor : graph[node]) {

        // Neighbor is currently in the DFS path.
        // This means we found a back edge.
        if (state[neighbor] == 1) {
            return true;
        }

        // Neighbor has not been visited yet.
        if (state[neighbor] == 0) {
            if (dfs(neighbor, graph, state)) {
                return true;
            }
        }

        // If state[neighbor] == 2,
        // it has already been completely processed.
        // Nothing needs to be done.
    }

    // We finished exploring this node completely.
    state[node] = 2;

    return false;
}

bool hasCycle(const vector<vector<int>>& graph)
{
    int n = graph.size();

    // 0 = unvisited
    // 1 = currently exploring
    // 2 = completely processed
    vector<int> state(n, 0);

    // Important for disconnected graphs.
    for (int i = 0; i < n; ++i) {

        if (state[i] == 0) {
            if (dfs(i, graph, state)) {
                return true;
            }
        }
    }

    return false;
}

int main()
{
    /*
        Directed graph:

        0 → 1 → 2
            ↑   ↓
            └── 3

        Cycle:
        1 → 2 → 3 → 1
    */

    int n = 4;

    vector<vector<int>> graph(n);

    graph[0].push_back(1);
    graph[1].push_back(2);
    graph[2].push_back(3);
    graph[3].push_back(1);

    if (hasCycle(graph)) {
        cout << "Graph contains a cycle\n";
    } else {
        cout << "Graph does not contain a cycle\n";
    }

    return 0;
}