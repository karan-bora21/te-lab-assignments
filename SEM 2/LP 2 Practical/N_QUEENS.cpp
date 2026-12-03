#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
    vector<vector<int>> board;
    vector<vector<int>> ans;
    vector<vector<vector<int>>> answer;

    Solution(int n) {
        board.resize(n, vector<int> (n));
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                board[i][j] = 0;
            }
        }
        ans.resize(n, vector<int> (n));
    }

    void solve(int row);
    void addSolution(vector<vector<int>> v);
    bool isSafe(int row, int col);

};

void Solution :: addSolution(vector<vector<int>> v) {
    answer.push_back(v);
}

bool Solution :: isSafe(int row, int col) {
    //check for column
    for(int i = 0; i < board[0].size(); i++) {
        if(board[i][col] == 1) {
            return false;
        }
    }

    //Check for upper left diagonal
    for(int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if(board[i][j] == 1) {
            return false;
        }
    }

    //Check for upper right diagonal
    for(int i = row, j = col; i >= 0 && j < board[0].size(); i--, j++) {
        if(board[i][j] == 1) {
            return false;
        }
    }

    return true;
}

void Solution :: solve(int row) {
    if(row == board.size()) {
        ans = board;
        addSolution(ans);
        return;
    }
    for(int col = 0; col < board[0].size(); col++) {
        if(isSafe(row, col)) {
            board[row][col] = 1;
            const char separator = ' ';
            const int nameWidth = 4;
            cout<<"Placing a new Queen"<<endl;
            for(int i = 0; i < 4; i++) {
                for(int j = 0; j < 4; j++) {
                    cout<<left<<setw(nameWidth)<<setfill(separator)<<board[i][j];
                }
                cout<<endl;
            }
            cout<<endl;
            solve(row + 1);
            board[row][col] = 0;
            cout<<"Backtracking to previous state"<<endl;
            for(int i = 0; i < 4; i++) {
                for(int j = 0; j < 4; j++) {
                    cout<<left<<setw(nameWidth)<<setfill(separator)<<board[i][j];
                }
                cout<<endl;
            }
            cout<<endl;
        }
    }
}

int main() {
    Solution s(4);
    s.solve(0);
    const char separator = ' ';
    const int nameWidth = 4;
    for(int i = 0; i <s. answer.size(); i++) {
        cout<<"Possible Solution"<<endl;
        for(int j = 0; j < s.answer[i].size(); j++) {
            for(int k = 0; k < s.answer[i][j].size(); k++) {
                cout<<left<<setw(nameWidth)<<setfill(separator)<<s.answer[i][j][k];
            }
            cout<<endl;
        }
    }
    return 0;
}