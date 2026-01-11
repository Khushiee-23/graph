class Solution {
public:
    void solve(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) return;
        
        int rows = board.size();
        int cols = board[0].size();
        
        // DFS function to mark border-connected 'O's
        function<void(int, int)> dfs = [&](int r, int c) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != 'O') {
                return;
            }
            board[r][c] = '#';  // Mark as safe/visited
            dfs(r + 1, c);
            dfs(r - 1, c);
            dfs(r, c + 1);
            dfs(r, c - 1);
        };
        
        // Mark all border 'O's and their connections
        for (int i = 0; i < rows; ++i) {
            if (board[i][0] == 'O') dfs(i, 0);
            if (board[i][cols - 1] == 'O') dfs(i, cols - 1);
        }
        for (int j = 0; j < cols; ++j) {
            if (board[0][j] == 'O') dfs(0, j);
            if (board[rows - 1][j] == 'O') dfs(rows - 1, j);
        }
        
        // Flip unmarked 'O's to 'X', restore '#' to 'O'
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (board[i][j] == 'O') {
                    board[i][j] = 'X';
                } else if (board[i][j] == '#') {
                    board[i][j] = 'O';
                }
            }
        }
    }
};