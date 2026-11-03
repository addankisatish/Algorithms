#include <iostream>
#include <vector>
#include <stack>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

    // 0 = unvisited, 1 = in progress (on stack), 2 = done
    bool dfsCycleCheck(int v, vector<int>& state, stack<int>& Stack) {
        state[v] = 1; // mark as in progress

        for (int neighbor : adj[v]) {
            if (state[neighbor] == 1) {
                return true; // back edge found -> cycle
            }
            if (state[neighbor] == 0) {
                if (dfsCycleCheck(neighbor, state, Stack))
                    return true;
            }
        }

        state[v] = 2; // mark as done
        Stack.push(v);
        return false;
    }

public:
    Graph(int V) : V(V) {
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    bool topologicalSort(vector<int>& result) {
        stack<int> Stack;
        vector<int> state(V, 0);

        for (int i = 0; i < V; i++) {
            if (state[i] == 0) {
                if (dfsCycleCheck(i, state, Stack)) {
                    return false; // cycle detected
                }
            }
        }

        while (!Stack.empty()) {
            result.push_back(Stack.top());
            Stack.pop();
        }
        return true;
    }
};

int main() {
    Graph g(6);
    g.addEdge(5, 2);
    g.addEdge(5, 0);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);
    // Uncomment to introduce a cycle:
    // g.addEdge(1, 4);

    vector<int> result;
    if (g.topologicalSort(result)) {
        cout << "Topological Sort: ";
        for (int v : result) cout << v << " ";
        cout << endl;
    } else {
        cout << "Graph has a cycle! No valid topological sort exists.\n";
    }

    return 0;
}