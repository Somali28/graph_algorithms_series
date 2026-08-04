#include <iostream>
#include <vector>
#include <queue>

using namespace std;

bool dfs(int src, int parent, vector<vector<int>> & adj, vector<int> & vis) {
    vis[src] = 1;

    for (auto node: adj[src]) {
        if(!vis[node]) {
            vis[node] = 1;
            dfs(node, src, adj, vis);
        }
        else if(node != parent)
            return true;
    }
    return false;
}

bool detectCycleDFS(int src, vector<vector<int>> & adj, vector<int> & vis) {
    return dfs(src, -1, adj, vis);
}

bool detectCycleBFS(int src, vector<vector<int>> & adj, vector<int> & vis) {
    vis[src] = 1;

    queue<pair<int, int>> q;
    q.push({src, -1});

    while(!q.empty()) {
        int currnode = q.front().first;
        int parent = q.front().second;
        q.pop();

        for(auto adjnode: adj[currnode]) {
            if(!vis[adjnode]) {
                vis[adjnode] = 1;
                q.push({adjnode, currnode});
            }
            else if(adjnode != parent)
                    return true;
        }
    }
    return false;
}

// Returns true if a cycle exists, false otherwise
bool isCycle(int V, vector<vector<int>>& adj) {
    vector<int> vis(V, 0);

    for (int i = 0; i < V; i++) {
        if(vis[i] == 0)
            if(detectCycleBFS(i, adj, vis))
                return true;
    }
    return false;
}

int main() {
    // V = number of vertices (0 to 4)
    int V = 5;
    vector<vector<int>> adj(V);

    // Component 1: Contains a cycle (0 - 1 - 2 - 0)
    adj[0].push_back(1); adj[1].push_back(0);
    adj[1].push_back(2); adj[2].push_back(1);
    adj[2].push_back(0); adj[0].push_back(2);

    // Component 2: Disconnected tree structure (3 - 4)
    adj[3].push_back(4); adj[4].push_back(3);

    cout << "Graph Adjacency List:" << endl;
    for (int i = 0; i < V; i++) {
        cout << i << " -> ";
        for (int neighbor : adj[i]) {
            cout << neighbor << " ";
        }
        cout << endl;
    }

    // Run cycle detection algorithm
    if (isCycle(V, adj)) {
        cout << "\nResult: Cycle detected in the graph!" << endl;
    } else {
        cout << "\nResult: No cycle detected in the graph." << endl;
    }

    return 0;
}
