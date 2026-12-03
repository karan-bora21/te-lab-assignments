#include <bits/stdc++.h>
#define I 9999
using namespace std;

class kruskals {
    vector<vector<int>> graph;
    vector<int> sets;
    vector<int> included;
    vector<vector<int>> tree;
    int nodes;

    public:
    kruskals(int nodes) {
        this -> nodes = nodes;
        sets.resize(nodes, -1);
        tree.resize(2, vector<int> (nodes - 1));
    }

    void input_graph();
    void display_graph();
    void minimum_spanning_tree();
    int find_parent(int u, vector<int> set);
    void cal_union(int u, int v, vector<int> &set);
    void display_minimum_spanning_tree();
};

void kruskals :: input_graph() {
    vector<int> start;
    vector<int> end;
    vector<int> weights;
    
    for(int i = 0; i < nodes; i++) {
        for(int j = i + 1; j < nodes; j++) {
            int present_edge;
            cout<<"Is there a edge between "<<i<<" and "<<j<<" (0/1): ";
            cin>>present_edge;
            if(present_edge == 1) {
                int weight;
                cout<<"Enter weight: ";
                cin>>weight; 
                start.push_back(i);
                end.push_back(j);
                weights.push_back(weight);    
            }
        }
    }

    graph.push_back(start);
    graph.push_back(end);
    graph.push_back(weights);

    included.resize(start.size(), 0);
}

void kruskals :: display_graph() {
    const char separator = ' ';
    const int namewidth = 5;
    const int namewidth1 = 12;

    for(int i = 0; i < 3; i++) {
        if(i == 0) {
            cout<<left<<setw(namewidth1)<<setfill(separator)<<"Start Edge";
        }
        else if(i == 1) {
            cout<<left<<setw(namewidth1)<<setfill(separator)<<"End Edge";
        }
        else if(i == 2) {
            cout<<left<<setw(namewidth1)<<setfill(separator)<<"Weights";
        }
        for(int j = 0; j < graph[i].size(); j++) {
            cout<<left<<setw(namewidth)<<setfill(separator)<<graph[i][j];
        }
        cout<<endl;
    }
}

int kruskals :: find_parent(int u, vector<int> set) {
    int x = u;

    while(set[x] > 0) {
        x = set[x];
    }

    return x;
}

void kruskals :: cal_union(int u, int v, vector<int> &set) {
    if(set[u] < set[v]) {
        set[u] += set[v];
        set[v] = u;
    }
    else {
        set[v] += set[u];
        set[u] = v;
    }
}

void kruskals :: minimum_spanning_tree() {
    int u, v, k;
    int i = 0;
    while(i < nodes - 1) {
        int min = I;

        for(int j = 0; j < graph[0].size(); j++) {
            if(included[j] != -1) {
                if(included[j] != -1 && graph[2][j] < min) {
                    min = graph[2][j];
                    u = graph[0][j];
                    v = graph[1][j];
                    k = j;
                }
            }
        }

        if(find_parent(u, sets) != find_parent(v, sets)) {
            tree[0][i] = u;
            tree[1][i] = v;

            cal_union(find_parent(u, sets), find_parent(v, sets), sets);
            i++;
        }

        included[k] = -1;
    }
}

void kruskals :: display_minimum_spanning_tree() {
    for(int i = 0; i < tree[0].size(); i++) {
        cout<<"("<<tree[0][i]<<","<<tree[1][i]<<")"<<endl;
    }
}

int main() {
    int nodes;
    cout<<"Enter the number of nodes: ";
    cin>>nodes;

    kruskals k(nodes);

    k.input_graph();
    k.display_graph();
    k.minimum_spanning_tree();
    k.display_minimum_spanning_tree();
    return 0;
}