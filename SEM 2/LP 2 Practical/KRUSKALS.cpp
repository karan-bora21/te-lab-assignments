#include <bits/stdc++.h>
#define I INT32_MAX
using namespace std;

class kruskals {
    vector<vector<int>> graph;
    vector<int> set;
    vector<int> included;
    vector<vector<int>> tree;
    int nodes;

    public:
    kruskals(int n) {
        nodes = n;
        
        for(int i = 0; i < nodes; i++) {
            set.push_back(-1);
        }

        tree.resize(2, vector<int> (nodes - 1));
    }

    void input_graph();
    void display_graph();
    void calculate_minimum_cost();
    void display_minimum_spanning_tree();
    void calculate_union(int parent_u, int parent_v, vector<int> &set);
    void find_cost();
    int find_parent(int u, vector<int> set);
};

void kruskals :: input_graph() {
    vector<int> start;
    vector<int> end;
    vector<int> cost;
    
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
                cost.push_back(weight);
            }
        }
    }

    graph.push_back(start);
    graph.push_back(end);
    graph.push_back(cost);

    included.resize(start.size());
    for(int i = 0; i < included.size(); i++) {
        included[i] = 0;
    }
}

void kruskals :: display_graph() {
    const char separator = ' ';
    const int nameWidth = 4;
    for(int i = 0; i < graph.size(); i++) {
        for(int j = 0; j < graph[i].size(); j++) {
            cout<<left<<setw(nameWidth)<<setfill(separator)<<graph[i][j];
        }
        cout<<endl;
    }
}

void kruskals :: calculate_union(int parent_u, int parent_v, vector<int> &set) {
    if(set[parent_u] < set[parent_v]) {
        set[parent_u] += set[parent_v];
        set[parent_v] = parent_u;
    }
    else {
        set[parent_v] += set[parent_u];
        set[parent_u] = parent_v;
    }
}

int kruskals :: find_parent(int u, vector<int> set) {
    int x = u;

    while(set[x] > 0) {
        x = set[x];
    }

    return x;
}

void kruskals :: calculate_minimum_cost() {
    int u, v, k;
    int i = 0;
    
    while(i < nodes - 1) {
        int min = I;
        
        for(int j = 0; j < graph[0].size(); j++) {
            if(included[j] != 1 && graph[2][j] < min) {
                min = graph[2][j];
                u = graph[0][j];
                v = graph[1][j];
                k = j;
            }
        }

        if(find_parent(u, set) != find_parent(v, set)) {
            tree[0][i] = u;
            tree[1][i] = v;

            calculate_union(find_parent(u, set), find_parent(v, set), set);
            i++;
        }

        included[k] = 1;
    }
    
}

void kruskals :: display_minimum_spanning_tree() {
    for(int i = 0; i < tree[0].size(); i++) {
        cout<<"("<<tree[0][i]<<","<<tree[1][i]<<")"<<endl;
    }
}

void kruskals :: find_cost() {
    int cost = 0;

    for(int i = 0; i < tree[0].size(); i++) {
        for(int j = 0; j < graph[0].size(); j++) {
            if(graph[0][j] == tree[0][i] && graph[1][j] == tree[1][i]) {
                cost += graph[2][j];
                break;
            }
        }
    }

    cout<<"Cost of minimum spanning tree is: "<<cost<<endl;
}

int main() {
    int nodes;
    cout<<"Enter the number of nodes: ";
    cin>>nodes;

    kruskals k(nodes);

    k.input_graph();
    k.display_graph();
    k.calculate_minimum_cost();
    k.display_minimum_spanning_tree();
    k.find_cost();
    return 0;
}
