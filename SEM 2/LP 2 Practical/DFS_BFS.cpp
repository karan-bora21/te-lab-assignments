#include <bits/stdc++.h>
using namespace std;

class dfs_bfs {
    public:
    vector<vector<int>> v;
    vector<string> city;
    unordered_map<string, pair<int, int>> m;
    int nodes;
    
    dfs_bfs(int n) {
        v.resize(n , vector<int> (n));
        nodes = n;
    }

    void input_city();
    void input_graph();
    void display_graph();
    void iterative_dfs();
    void iterative_bfs();
    void recursive_dfs(string city_name);
    void recursive_bfs(queue<string> &q);
};

void dfs_bfs :: input_city() {
    for(int i = 0; i < nodes; i++) {
        string city_input;
        cout<<"Enter city name: ";
        cin>>city_input;
        city.push_back(city_input);
        m[city_input] = {i, 0};
    }
}

void dfs_bfs :: input_graph() {
    for(int i = 0; i < nodes; i++) {
        for(int j = i; j < nodes; j++) {
            if(j == i) {
                v[i][j] = 0;
            } else {
                int present_edge;
                cout<<"Is there a route between "<<city[i]<<" and "<<city[j]<<"?(0/1): ";
                cin>>present_edge;
                v[i][j] = v[j][i] = present_edge;
            }
        }
    }
}

void dfs_bfs :: display_graph() {
    const char separator = ' ';
    const int nameWidth = 15;

    cout<< left << setw(nameWidth) <<setfill(separator) << "City";

    for(int i = 0; i < city.size(); i++) {
        cout<< left << setw(nameWidth) <<setfill(separator) << city[i];
    }
    cout<<endl;

    for(int i = 0; i < v.size(); i++) {
        cout<< left << setw(nameWidth) <<setfill(separator) << city[i];
        for(int j = 0; j < v[0].size(); j++) {
            cout<< left << setw(nameWidth) <<setfill(separator) << v[i][j];
        }
        cout<<endl;
    }
}

void dfs_bfs :: iterative_dfs() {
    stack<string> s;

    s.push(city[1]);
    m[city[1]].second = 1;
    
    while(!s.empty()) {
        string temp = s.top();
        int index = m[temp].first;
        cout<<temp<<" ";
        s.pop();

        for(int i = 0; i < v[index].size(); i++) {
            if(v[index][i] == 1 && m[city[i]].second == 0) {
                s.push(city[i]);
                m[city[i]].second = 1;
            }
        }
    }
}

void dfs_bfs :: iterative_bfs() {
    queue<string> q;

    q.push(city[0]);
    q.push("");
    m[city[0]].second = 1;

    while(!q.empty()) {
        string temp = q.front();
        int index = m[temp].first;
        q.pop();
        
        if(temp == "") {
            if(!q.empty()) {
                q.push("");
            }
            cout<<endl;
        } 
        else {
            cout<<temp<<" ";

            for(int i = 0; i < v[index].size(); i++) {
                if(v[index][i] == 1 && m[city[i]].second == 0) {
                    q.push(city[i]);
                    m[city[i]].second = 1;
                }
            }
        }
    }
}

void dfs_bfs :: recursive_dfs(string city_name) {
    cout<<city_name<<" ";

    m[city_name].second = 1;
    int index = m[city_name].first;

    for(int i = 0; i < v[index].size(); i++) {
        if(v[index][i] == 1 && m[city[i]].second == 0) {
            recursive_dfs(city[i]);
        }
    }
}

void dfs_bfs :: recursive_bfs(queue<string> &q) {
    if(q.empty()) {
        return;
    }

    string temp = q.front();
    int index = m[temp].first;
    q.pop();

    if(temp == "") {
        if(!q.empty()) {
            q.push("");
        }
        cout<<endl;
    }
    else {
        cout<<temp<<" ";
        for(int i = 0; i < v[index].size(); i++) {
            if(v[index][i] == 1 && m[city[i]].second == 0) {
                q.push(city[i]);
                m[city[i]].second = 1;
            }
        }
    }

    recursive_bfs(q);
}

int main() {
    int x;
    cout<<"Enter the number of cities: ";
    cin>>x;

    dfs_bfs db(x);

    db.input_city();
    db.input_graph();
    db.display_graph();
    db.recursive_dfs(db.city[1]);
    

    return 0;
}