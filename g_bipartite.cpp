#include <iostream>
#include <vector>
#include <queue>

using namespace std;

bool DFS(int src, vector<vector<int>>& adj, vector<int>& color) {
    int p_color = color[src];
    int n_color = ~p_color;
    for (auto node : adj[src]) {
        if(color[node] == -1) {
            color[node] = n_color;
            DFS(node, adj, color);
        }
        else if(color[node] == p_color) return false;
    }
    return true;
}

bool isBipartiteDFS(int V, vector<vector<int>>& adj) {
    vector<int> color(V, -1);
    color[0] = 0;
    return DFS(0, adj, color);
}

bool isBipartiteBFS(int V, vector<vector<int>>& adj) {
    vector<int> color(V, -1);
    queue<int>q;
    q.push(0);
    color[0] = 0;

    while(!q.empty()) {
        int curr_node = q.front();
        q.pop();
        int p_color = color[curr_node];
        int n_color = ~p_color;
        for (auto node : adj[curr_node]) {
            if(color[node] == -1) {
                color[node] = n_color;
                q.push(node);
            }
            else if(color[node] == p_color) return false;
        }
    }
    return true;
}

int main() {
    // ==========================================
    // CASE 1: Bipartite Graph (Should Pass / Return True)
    // Structure: A square loop 0 - 1 - 2 - 3 - 0 (Even-length cycle)
    // ==========================================
    int V1 = 4;
    vector<vector<int>> adj1(V1);
    
    adj1[0].push_back(1); adj1[1].push_back(0);
    adj1[1].push_back(2); adj1[2].push_back(1);
    adj1[2].push_back(3); adj1[3].push_back(2);
    adj1[3].push_back(0); adj1[0].push_back(3);

    cout << "--- CASE 1: Even Cycle Graph ---" << endl;
    if (isBipartiteDFS(V1, adj1)) {
        cout << "Result: Graph is Bipartite! (Pass)" << endl;
    } else {
        cout << "Result: Graph is NOT Bipartite! (Fail)" << endl;
    }

    cout << endl;

    // ==========================================
    // CASE 2: Non-Bipartite Graph (Should Fail / Return False)
    // Structure: A triangle loop 0 - 1 - 2 - 0 (Odd-length cycle)
    // ==========================================
    int V2 = 3;
    vector<vector<int>> adj2(V2);

    adj2[0].push_back(1); adj2[1].push_back(0);
    adj2[1].push_back(2); adj2[2].push_back(1);
    adj2[2].push_back(0); adj2[0].push_back(2);

    cout << "--- CASE 2: Odd Cycle Graph ---" << endl;
    if (isBipartiteDFS(V2, adj2)) {
        cout << "Result: Graph is Bipartite! (Pass)" << endl;
    } else {
        cout << "Result: Graph is NOT Bipartite! (Fail)" << endl;
    }

    return 0;
}
