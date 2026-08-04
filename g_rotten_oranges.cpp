#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<int>deltaRow = {0, -1, 0, +1};
vector<int>deltaCol = {-1, 0, +1, 0};

int orangesRotting(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> vis(n, vector<int>(m,0));
    queue<pair<pair<int, int>, int>> q;

    for(int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if(grid[i][j] == 2) {
                q.push({{i,j},0});
                vis[i][j] = 2;
            }
        }
    }
    int tm = 0;
    while(!q.empty()) {
        int row = q.front().first.first;
        int col = q.front().first.second;
        int t = q.front().second;
        q.pop();
        tm = max(tm, t);

        for (int i = 0; i < 4; i++) {
            int uRow = row + deltaRow[i];
            int uCol = col + deltaCol[i];

            if(uRow >= 0 && uRow < n &&
               uCol >= 0 && uCol < m) {
                if(vis[uRow][uCol] != 2 && grid[uRow][uCol] == 1) {
                vis[uRow][uCol] = 2;
                q.push({{uRow, uCol}, t + 1});
                }
               }
        }
    }

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(vis[i][j] !=2 && grid[i][j] == 1) 
                return -1;
        }
    }
    return tm;
}

int main() {
    // 0: Empty cell, 1: Fresh orange, 2: Rotten orange
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };

    cout << "Initial Grid state:" << endl;
    for (const auto& row : grid) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }

    // Calculate minimum time required to rot all oranges
    int minutes = orangesRotting(grid);

    cout << "\nResult:" << endl;
    if (minutes == -1) {
        cout << "It is impossible to rot all fresh oranges (-1)." << endl;
    } else {
        cout << "All oranges rotted in " << minutes << " minutes." << endl;
    }

    return 0;
}
