#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<int>deltaRow = {0, -1, 0, +1};
vector<int>deltaCol = {-1, 0, +1, 0};

void dfs(vector<vector<int>>& grid, int row, int col, int newColor, int originalColor) {
    int n = grid.size();
    int m = grid[0].size();

    grid[row][col] = newColor;

    for (int i = 0; i < 4; i++) {
        int uRow = row + deltaRow[i];
        int uCol = col + deltaCol[i];
        if(uRow >= 0 && uRow < n &&
            uCol >= 0 && uCol < m )
            {
            if(grid[uRow][uCol] == originalColor) {
                grid[uRow][uCol] = newColor;
                dfs(grid, uRow, uCol, newColor, originalColor);
            }
        }
    }
}


void floodFillDFS(vector<vector<int>>& grid, int startRow, int startCol, int newColor) {
    int originalColor = grid[startRow][startCol];
    if(originalColor == newColor)
        return;
    dfs(grid, startRow, startCol, newColor, originalColor);
}

void floodFillBFS(vector<vector<int>>& grid, int startRow, int startCol, int newColor) {
    int originalColor = grid[startRow][startCol];
    if(originalColor == newColor)
        return;

    int n = grid.size();
    int m = grid[0].size();

    queue<pair<int,int>>q;
    grid[startRow][startCol] = newColor;
    q.push({startRow, startCol});

    while(!q.empty()) {
        auto [currentRow, currentCol] = q.front(); 
        q.pop();
        for (int i = 0; i < 4; i++) {
            int uRow = currentRow + deltaRow[i];
            int uCol = currentCol + deltaCol[i];
            if(uRow >= 0 && uRow < n &&
               uCol >= 0 && uCol < m )
               {
                if(grid[uRow][uCol] == originalColor) {
                    grid[uRow][uCol] = newColor;
                    q.push({uRow, uCol});
                }
               }
        }
    }
}

int main() {
    // Example 2D grid (image pixels)
    vector<vector<int>> grid = {
        {1, 1, 1, 0, 0},
        {1, 1, 0, 2, 2},
        {0, 1, 1, 2, 3},
        {4, 4, 1, 1, 1}
    };

    // Starting coordinates (row 1, column 1) and target new color
    int startRow = 1;
    int startCol = 1;
    int newColor = 5;

    cout << "Original Grid:" << endl;
    for (const auto& row : grid) {
        for (int cell : row) cout << cell << " ";
        cout << endl;
    }

    // Run the flood fill algorithm
    floodFillBFS(grid, startRow - 1, startCol - 1, newColor);
    floodFillDFS(grid, startRow - 1, startCol - 1, 1);

    cout << "\nFlooded Grid (Filled starting from [" << startRow << "][" << startCol << "]):" << endl;
    for (const auto& row : grid) {
        for (int cell : row) cout << cell << " ";
        cout << endl;
    }

    return 0;
}