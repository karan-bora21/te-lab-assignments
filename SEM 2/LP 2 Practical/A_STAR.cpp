#include <bits/stdc++.h>
using namespace std;

pair<int, int> findPosition(vector< vector<int>> initial_state) {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(initial_state[i][j] == -1) {
                return {i, j};
            }
        }
    }
}

int cal_heuristic(vector <vector <int>> arr, vector <vector <int>> final_state) {
    int heuristic = 0;
    
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(arr[i][j] != final_state[i][j]) {
                heuristic++;
            }
        }
    }

    return heuristic;
}

void shift_up(vector <vector <int>> initial_state, vector <vector <int>> &up, int pos_row, int pos_col) {
    up = initial_state;
    int temp = up[pos_row][pos_col];
    up[pos_row][pos_col] = up[pos_row - 1][pos_col];
    up[pos_row - 1][pos_col] = temp;
}

void shift_down(vector <vector<int>> initial_state, vector <vector <int>> &down, int pos_row, int pos_col) {
    down = initial_state;
    int temp = down[pos_row][pos_col];
    down[pos_row][pos_col] = down[pos_row + 1][pos_col];
    down[pos_row + 1][pos_col] = temp;
}

void shift_left(vector <vector <int>> initial_state, vector <vector<int>> &left, int pos_row, int pos_col) {
    left = initial_state;
    int temp = left[pos_row][pos_col];
    left[pos_row][pos_col] = left[pos_row][pos_col - 1];
    left[pos_row][pos_col - 1] = temp;
}

void shift_right(vector <vector <int>> initial_state, vector <vector<int>> &right, int pos_row, int pos_col) {
    right = initial_state;
    int temp = right[pos_row][pos_col];
    right[pos_row][pos_col] = right[pos_row][pos_col + 1];
    right[pos_row][pos_col + 1] = temp;
}

void puzzle(vector <vector<int>> initial_state, vector<vector<int>> final_state, vector<vector<vector<int>>> &previous_state) {
    if(initial_state == final_state) {
        return;
    }
    
    pair<int, int> p = findPosition(initial_state);
    int pos_row = p.first;
    int pos_col = p.second;

    vector <vector <int>> up;
    vector <vector <int>> down;
    vector <vector <int>> left;
    vector <vector <int>> right;

    int u_heuristic = 999999, d_heuristic = 999999, l_heuristic = 999999, r_heuristic = 999999;

    if(pos_row > 0) {
        shift_up(initial_state, up, pos_row, pos_col);
        u_heuristic = cal_heuristic(up, final_state);
    }   
    if(pos_row < 2) {
        shift_down(initial_state, down, pos_row, pos_col);
        d_heuristic = cal_heuristic(down, final_state);
    }
    if(pos_col > 0) {
        shift_left(initial_state, left, pos_row, pos_col);
        l_heuristic = cal_heuristic(left, final_state);
    }
    if(pos_col < 2) {
        shift_right(initial_state, right, pos_row, pos_col);
        r_heuristic = cal_heuristic(right, final_state);
    }

    map<pair<char, int>, vector<vector<int>>> m;
    if(u_heuristic != 999999) {
        m[{'u', u_heuristic}] = up;
    }
    if(d_heuristic != 999999) {
        m[{'d', d_heuristic}] = down;
    }
    if(l_heuristic != 999999) {
        m[{'l', l_heuristic}] = left;
    }
    if(r_heuristic != 999999) {
        m[{'r', r_heuristic}] = right;
    }
    // m[u_heuristic] = up;
    // m[d_heuristic] = down;
    // m[l_heuristic] = left;
    // m[r_heuristic] = right;

    // vector<int> heuristic = {u_heuristic, d_heuristic, l_heuristic, r_heuristic};
    int m_heuristic = 999999;
    char m_char;
    // int m_heuristic_idx = 0;

    for(auto &it : m) {
        if((it.first.second < m_heuristic) && (find(previous_state.begin(), previous_state.end(), it.second) == previous_state.end())) {
            m_heuristic = it.first.second;
            m_char = it.first.first;
        }
    }
    
    // for(int i = 0; i < heuristic.size(); i++) {
    //     if(heuristic[i] < m_heuristic) {
    //         m_heuristic = heuristic[i];
    //         m_heuristic_idx = i;
    //     }
    // }

    cout<<m_heuristic<<endl;
    cout<<u_heuristic<<" "<<d_heuristic<<" "<<l_heuristic<<" "<<r_heuristic<<endl;

    if(m_heuristic == u_heuristic && m_char == 'u') {
        cout<<"u"<<endl;
        // previous_state.push_back( m[{'u', u_heuristic}]);
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                cout<<up[i][j]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
        puzzle(up, final_state, previous_state);
        cout<<endl;
    } else if(m_heuristic == d_heuristic && m_char == 'd') {
        cout<<"d"<<endl;
        // previous_state.push_back(m[{'d', d_heuristic}]);
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                cout<<down[i][j]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
        puzzle(down, final_state, previous_state);
        cout<<endl;
    } else if(m_heuristic == l_heuristic && m_char == 'l') {
        cout<<"l"<<endl;
        // previous_state.push_back(m[{'l', l_heuristic}]);
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                cout<<left[i][j]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
        puzzle(left, final_state, previous_state);
        cout<<endl;
    } else if(m_heuristic == r_heuristic && m_char == 'r') {
        cout<<"r"<<endl;
        // previous_state.push_back(m[{'r', r_heuristic}]);
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                cout<<right[i][j]<<" ";
            }
            cout<<endl;
        }
        cout<<endl;
        puzzle(right, final_state, previous_state);
        cout<<endl;
    }
}

int main() {
    vector<vector<int>> initial_state = {
        {-1, 2, 3},
        {4, 5, 6},
        {7, 8, 1}
    };

    vector<vector<int>> final_state = {
        {1, 2, 3},
        {8, 4, 6},
        {7, 5, -1}
    };

    vector<vector<vector<int>>> previous_state;
    previous_state.push_back(initial_state);

    puzzle(initial_state, final_state, previous_state); 
    return 0;
}