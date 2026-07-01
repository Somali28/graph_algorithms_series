#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m; // n - Nodes, m - Edges
    cin >> n >> m;

    // Create adjacency matrix intialised to zero.
    // Initialise the matrix to 0.
    vector<vector<int>> adj_mat(n + 1, vector<int>(n + 1, 0));
    for(int i = 0; i <m; i++) {
        int u,v;
        cin >> u >> v;
        adj_mat[u][v] = 1;
        adj_mat[v][u] = 1;
    }

    // Print the adjacency matrix
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            cout << adj_mat[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
