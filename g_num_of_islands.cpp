#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    // Helper BFS to traverse and mark a single island
    void bfs(int r, int c, vector<vector<char>>& grid, vector<vector<bool>>& visited) {
        int rows = grid.size();
        int cols = grid[0].size();

        queue<pair<int, int>> q;
        q.push({r, c});
        visited[r][c] = true;

        // Directions: Up, Down, Left, Right
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        while(!q.empty()) {
            pair<int, int> curr = q.front();
            q.pop();
            int currR = curr.first;
            int currC = curr.second;

            for(int i = 0; i < 4; i++) {
                int nr = currR + dr[i];
                int nc = currC + dc[i];

                // Check bounds, if land, and if not visited
                if(nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                   grid[nr][nc] == '1' && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }
    }

    int numIslands(vector<vector<char>>& grid) {
        if(grid.empty()) return 0;

        int rows = grid.size();
        int cols = grid[0].size();
        int count = 0;

        // Visited array to keep track of processed land cells
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                // If we find unvisited land, it's a new island
                if(grid[i][j] == '1' && !visited[i][j]) {
                    count++;
                    bfs(i, j, grid, visited); // Traverse the whole island
                }
            }
        }
        return count;
    }
};

// --- Test Case ---
int main() {
    Solution sol;

    // Test Case: 3 Islands
    // Island 1: Top-left cluster
    // Island 2: Bottom-right single cell
    // Island 3: Bottom-left single cell
    vector<vector<char>> grid = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}
    };

    cout << "Number of Islands: " << sol.numIslands(grid) << endl;
    // Expected Output: 3

    return 0;
}
