#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Returns the topological order, or an empty vector if the graph has a
// cycle (no valid topological order exists).
vector<int> topoSortKahn(int V, vector<vector<int>>& adj) {
    vector<int> inDegree(V, 0);
    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            inDegree[v]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < V; i++) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            inDegree[v]--;
            if (inDegree[v] == 0) {
                q.push(v);
            }
        }
    }

    if ((int)order.size() != V) {
        // Cycle detected -- not all vertices could reach in-degree 0
        return {};
    }
    return order;
}

// Verifies that `order` is a valid topological order for the given edges:
// every edge u->v must have u appear before v in `order`.
bool verifyOrder(int V, vector<pair<int,int>>& edges, vector<int>& order) {
    if ((int)order.size() != V) return false;
    vector<int> position(V);
    for (int i = 0; i < (int)order.size(); i++) {
        position[order[i]] = i;
    }
    for (auto& e : edges) {
        if (position[e.first] >= position[e.second]) return false;
    }
    return true;
}

int main() {
    // ---- Test 1: classic "getting dressed" style DAG ----
    {
        int V = 6;
        vector<vector<int>> adj(V);
        vector<pair<int,int>> edges = {{5,0},{4,0},{5,2},{2,3},{3,1},{4,1}};
        for (auto& e : edges) adj[e.first].push_back(e.second);

        vector<int> order = topoSortKahn(V, adj);
        cout << "Test 1: order = [";
        for (int i = 0; i < (int)order.size(); i++) cout << order[i] << (i + 1 < (int)order.size() ? "," : "");
        cout << "]  valid=" << (verifyOrder(V, edges, order) ? "true" : "false") << endl;
    }

    // ---- Test 2: simple linear chain 0->1->2->3->4 ----
    {
        int V = 5;
        vector<vector<int>> adj(V);
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,3},{3,4}};
        for (auto& e : edges) adj[e.first].push_back(e.second);

        vector<int> order = topoSortKahn(V, adj);
        cout << "Test 2: order = [";
        for (int i = 0; i < (int)order.size(); i++) cout << order[i] << (i + 1 < (int)order.size() ? "," : "");
        cout << "]  valid=" << (verifyOrder(V, edges, order) ? "true" : "false") << endl;
    }

    // ---- Test 3: graph with a cycle -> should return empty ----
    {
        int V = 3;
        vector<vector<int>> adj(V);
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,0}};  // cycle
        for (auto& e : edges) adj[e.first].push_back(e.second);

        vector<int> order = topoSortKahn(V, adj);
        cout << "Test 3 (cycle): order size = " << order.size() << endl;
    }

    // ---- Test 4: disconnected graph (two independent chains) ----
    {
        int V = 6;
        vector<vector<int>> adj(V);
        vector<pair<int,int>> edges = {{0,1},{1,2},{3,4},{4,5}};
        for (auto& e : edges) adj[e.first].push_back(e.second);

        vector<int> order = topoSortKahn(V, adj);
        cout << "Test 4 (disconnected): order = [";
        for (int i = 0; i < (int)order.size(); i++) cout << order[i] << (i + 1 < (int)order.size() ? "," : "");
        cout << "]  valid=" << (verifyOrder(V, edges, order) ? "true" : "false") << endl;
    }

    // ---- Test 5: no edges at all ----
    {
        int V = 4;
        vector<vector<int>> adj(V);
        vector<pair<int,int>> edges = {};
        vector<int> order = topoSortKahn(V, adj);
        cout << "Test 5 (no edges): order size = " << order.size() << endl;
    }

    return 0;
}