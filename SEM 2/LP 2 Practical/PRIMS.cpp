#include <bits/stdc++.h>
#define I 9999
using namespace std;

class prims {
    vector<vector<int>> graph;
    vector<int> near;
    vector<vector<int>> edge;
    int nodes;

    public:
    prims(int n) {
        nodes = n;
        graph.resize(nodes, vector<int> (nodes));
        
        near.resize(nodes);
        for(int i = 0; i < near.size(); i++) {
            near[i] = I;
        }

        edge.resize(2, vector<int> (nodes - 1));
        for(int i = 0; i < 2; i++) {
            for(int j = 0; j < edge[0].size(); j++) {
                edge[i][j] = 0;
            }
        }
    }

    void input_graph();
    void display_graph();
    void calculate_minimum_cost();
    void display_minimum_spanning_tree();
};

void prims :: input_graph() {
    for(int i = 0; i < nodes; i++) {
        for(int j = i; j < nodes; j++) {
            if(i == j) {
                graph[i][j] = I;
            }
            else{
                int present_edge;
                cout<<"Is there a edge between "<<i<<" and "<<j<<"(0/1): ";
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

void prims :: display_graph() {
    const char separator = ' ';
    const int nameWidth = 4;

    for(int i = 0; i < nodes; i++) {
        for(int j = 0; j < nodes; j++) {
            if(graph[i][j] == I) {
                cout<< left << setw(nameWidth) << setfill(separator) << "I";
            }
            else {
                cout<< left << setw(nameWidth) << setfill(separator) << graph[i][j];
            }
        }
        cout<<endl;
    }
}

void prims :: calculate_minimum_cost() {
    int min = I;
    int u, v, k;

    for(int i = 0; i < nodes; i++) {
        for(int j = i; j < nodes; j++) {
            if(graph[i][j] < min) {
                min = graph[i][j];
                u = i;
                v = j;
            }
        }
    }

    edge[0][0] = u;
    edge[1][0] = v;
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

        edge[0][i] = k;
        edge[1][i] = near[k];
        near[k] = -1;

        for(int i = 0; i < near.size(); i++) {
            if(near[i] != -1) {
                if(graph[i][k] < graph[i][near[i]]) {
                    near[i] = k;
                }
            }
        }
    }
}

void prims :: display_minimum_spanning_tree() {
    for(int i = 0; i < nodes - 1; i++) {
        cout<<"("<<edge[0][i]<<", "<<edge[1][i]<<")"<<endl;
    }
}

int main() {
    int nodes;
    cout<<"Enter the number of nodes in graph: ";
    cin>>nodes;

    prims p(nodes);

    p.input_graph();
    p.display_graph();
    p.calculate_minimum_cost();
    p.display_minimum_spanning_tree();
    return 0;
}