#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int m, n;

    vector<vector<bool>> atlantic, pacific;

    vector<vector<int>> ans;

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& matrix) {
        if (matrix.empty()) return ans;
        m = matrix.size();
        n = matrix[0].size();
        atlantic = vector<vector<bool>>(m, vector<bool>(n, false));
        pacific = vector<vector<bool>>(m, vector<bool>(n, false));
        for (int i = 0; i < m; i++) {
            dfs(matrix, pacific, INT_MIN, i, 0);
            dfs(matrix, atlantic, INT_MIN, i, n - 1);
        }
        for (int i = 0; i < n; i++) {
            dfs(matrix, pacific, INT_MIN, 0, i);
            dfs(matrix, atlantic, INT_MIN, m - 1, i);
        }
        return ans;
    }

    void dfs(vector<vector<int>>& matrix, vector<vector<bool>>& visited, int prevHeight, int i, int j) {
        if (i < 0 || i >= m || j < 0 || j >= n || visited[i][j] || matrix[i][j] < prevHeight)
            return;
        visited[i][j] = true;
        if (pacific[i][j] && atlantic[i][j])
            ans.push_back({ i, j });
        dfs(matrix, visited, matrix[i][j], i + 1, j);
        dfs(matrix, visited, matrix[i][j], i - 1, j);
        dfs(matrix, visited, matrix[i][j], i, j + 1);
        dfs(matrix, visited, matrix[i][j], i, j - 1);
    }
};

int main()
{
    vector<vector <int>> heights = { {1, 2, 2, 3, 5}, {3, 2, 3, 4, 4},
        {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4} };
    Solution solution;
    vector<vector <int>> res = solution.pacificAtlantic(heights);
    for (int i = 0; i < res.size(); i++) {
        cout << res[i][0] << " " << res[i][1] << "\n";
    }
}