#include <bits/stdc++.h>
#define I 9999
using namespace std;

class prims {
    public:
    unordered_map<int, string> city;
    vector<vector<int>> graph;
    vector<vector<int>> tree;
    vector<int> near;
    int nodes;

    prims(int n) {
        nodes = n;
        graph.resize(nodes, vector<int> (nodes));
        tree.resize(2, vector<int> (nodes - 1));
        near.resize(nodes);
        for(int i = 0; i < nodes; i++) {
            near[i] = I;
        }
    }

    void input_city();
    void input_graph();
    void display_graph();
    void minimum_spanning_tree();
    void display_minimum_spanning_tree();
};

void prims :: input_city() {
    for(int i = 0; i < nodes; i++) {
        string cities;
        cout<<"Enter city name: ";
        cin>>cities;
        city[i] = cities;
    }
}


void prims :: input_graph() {
    for(int i = 0; i < nodes; i++) {
        for(int j = i; j < nodes; j++) {
            if(i == j) {
                graph[i][j] = I;
            }
            else {
                int present_edge;
                cout<<"Is there a edge between "<<city[i]<<" and "<<city[j]<<" (0/1): ";
                cin>>present_edge;

                if(present_edge == 1) {
                    int weight;
                    cout<<"Enter weight: ";
                    cin>>weight;
                    graph[i][j] = graph[j][i] = weight;
                }
                else {
                    graph[i][j] = graph[j][i] = I;
                }
            }
        }
    }
}

void prims :: minimum_spanning_tree() {
    int u, v, k;
    int min = I;
    
    for(int i = 0; i < nodes; i++) {
        for(int j = i; j < nodes; j++) {
            if(graph[i][j] < min) {
                min = graph[i][j];
                u = i;
                v = j;
            }
        }
    }

    tree[0][0] = u;
    tree[1][0] = v;
    near[u] = near[v] = -1;

    for(int i = 0; i < near.size(); i++) {
        if(near[i] != -1) {
            if(graph[u][i] < graph[v][i]) {
                near[i] = u;
            }
            else {
                near[i] = v;
            }
        }
    }

    for(int i = 1; i < nodes; i++) {
        min = I;

        for(int j = 0; j < near.size(); j++) {
            if(near[j] != -1) {
                if(graph[j][near[j]] < min) {
                    min = graph[j][near[j]];
                    k = j;
                }
            }
        }

        tree[0][i] = k;
        tree[1][i] = near[k];
        near[k] = -1;

        for(int j = 0; j < near.size(); j++) {
            if(near[j] != -1) {
                if(graph[k][j] < graph[j][near[j]]) {
                    near[j] = k;
                }
            }
        }
    }

}

void prims :: display_graph() {
    const char separator = ' ';
    const int name_width = 12;

    cout<<left<<setw(name_width)<<setfill(separator)<<"City";
    for(int i = 0; i < nodes; i++) {
        cout<<left<<setw(name_width)<<setfill(separator)<<city[i];
    }
    cout<<endl;

    for(int i = 0; i < nodes; i++) {
        cout<<left<<setw(name_width)<<setfill(separator)<<city[i];
        for(int j = 0; j < nodes; j++) {
            if(graph[i][j] == I) {
                cout<<left<<setw(name_width)<<setfill(separator)<<"I";
            }
            else {
                cout<<left<<setw(name_width)<<setfill(separator)<<graph[i][j];
            }
        }
        cout<<endl;
    }
}

void prims :: display_minimum_spanning_tree() {
    for(int i = 0; i < tree[0].size(); i++) {
        cout<<"("<<city[tree[0][i]]<<","<<city[tree[1][i]]<<")"<<endl;
    }
}

int main() {
    int nodes;
    cout<<"Enter the number of cities: ";
    cin>>nodes;
    prims p(nodes);

    p.input_city();
    p.input_graph();
    p.display_graph();
    p.minimum_spanning_tree();
    p.display_minimum_spanning_tree();
    return 0;
}