#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        void addSolution(vector<vector<int>> &ans, vector<vector<int>> &board) {
            for(int i = 0; i < board.size(); i++) {
                for(int j = 0; j < board[i].size(); j++) {
                    ans[i][j] = board[i][j];
                }
            }
        }

        //Function to check whether placing queen at board[row, col] is safe
        bool isSafe(int row, int col, vector<vector<int>> board) {
            //check for column
            for(int i = 0; i < row; i++) {
                if(board[i][col] == 1) {
                    return false;
                }
            }

            //check for upper left diagonal
            for(int i = row, j = col; i >=0 && j >=0; i--, j--) {
                if(board[i][j] == 1) {
                    return false;
                }
            }

            //check for upper right diagonal
            for(int i = row, j = col; i >= 0 && j < board[i].size(); i--, j++) {
                if(board[i][j] == 1) {
                    return false;
                }
            }

            //we can safely place the queen
            return true;
        }

        void solve(int row, vector<vector<int>> &ans, vector<vector<int>> &board) {
            if(row == board.size()) {
                addSolution(ans, board);
                return;
            }

            for(int col = 0; col < board[row].size(); col++) {     
                if(isSafe(row, col, board)) {                      
                    board[row][col] = 1;                           
                    solve(row + 1, ans, board); 
                    board[row][col] = 0;
                }
            }
        }

        vector<vector<int>> solveNQueens(int n) {
            vector<vector<int>> board(n, vector<int>(n, 0));
            vector<vector<int>> ans(n, vector<int>(n, 0));

            solve(0, ans, board);
            return ans;
        }
};

int main() {
    Solution s;
    vector<vector<int>> ans = s.solveNQueens(4);

    for(int i = 0; i < ans.size(); i++) {
        for(int j = 0; j < ans[i].size(); j++) {
            cout<<ans[i][j]<<" ";
        }
        cout<<endl;
    }

    return 0;
}