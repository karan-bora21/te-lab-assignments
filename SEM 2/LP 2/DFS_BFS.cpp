#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

class DFS_BFS {
    
};

void iterative_bfs(int nodes, int start_node, int adj_mat[8][8], vector<int> visited){
    queue<int> q;
    visited[start_node] = 1;
    q.push(start_node);

    while(!q.empty()){
        int current_node = q.front();
        q.pop();
        cout<<current_node<<" ";

        for(int neighbour=0; neighbour<8; neighbour++) {
            //cout<<adj_mat[current_node][neighbour]<<" ";
            if(adj_mat[current_node][neighbour] == 1 && visited[neighbour] == 0){
                q.push(neighbour);
                visited[neighbour] = 1;
            }
        }
    }
}

void recursive_bfs(int nodes, int adj_mat[8][8], vector<int> visited, queue<int> &q){
    if(q.empty()){
        return;
    }
    
    int current_node = q.front();
    q.pop();
    cout<<current_node<<" ";

    for(int neighbour=0; neighbour<8; neighbour++) {
        //cout<<adj_mat[current_node][neighbour]<<" ";
        if(adj_mat[current_node][neighbour] == 1 && visited[neighbour] == 0){
            q.push(neighbour);
            visited[neighbour] = 1;
        }
    }
    recursive_bfs(nodes, adj_mat, visited, q);

}

void iterative_dfs(int nodes, int start_node, int adj_mat[8][8], vector<int> visited){
    stack<int> st;
    visited[start_node] = 1;
    st.push(start_node);

    while(!st.empty()){
        int current_node = st.top();
        st.pop();
        cout<<current_node<<" ";

        for(int neighbour=0; neighbour<8; neighbour++){
            if(adj_mat[current_node][neighbour] == 1 && visited[neighbour] == 0){
                visited[neighbour] = 1;
                st.push(neighbour);
            }
        }
    }
}

void recursive_dfs(int start_node, int adj_mat[8][8], vector<int> &visited){
    if(visited[start_node] == 0){
        cout<<start_node<<" ";
    }
    visited[start_node] = 1;

    for(int neighbour=0; neighbour<8; neighbour++){
        if(adj_mat[start_node][neighbour] == 1 && visited[neighbour] == 0){
            recursive_dfs(neighbour, adj_mat, visited);
        }
    }
}

int main(){
    //Enter number of nodes
    int nodes;
    cout<<"Enter the number of nodes:";
    cin>>nodes;

    //Enter adjacency matrix
    int adj_mat[8][8];
    for(int i=0; i<nodes; i++){
        for(int j=i; j<nodes; j++){
            if(j == i){
                adj_mat[i][j] = 0;
            }
            else{
                int present_edge;
                cout<<"Is there a edge between "<<i<<" "<<j<<" (0/1):";
                cin>>present_edge;
                adj_mat[i][j] = adj_mat[j][i] = present_edge;
            }
        }
    }

    //Print adjacency matrix
    cout<<"Adjacency Matrix:"<<endl;
    for(int i=0; i<nodes; i++){
        for(int j=0; j<nodes; j++){
            cout<<adj_mat[i][j]<<" ";
        }
        cout<<endl;
    }

    //Declaring visited array
    vector<int> visited(nodes, 0);

    //Calling iterative DFS
    cout<<"Iterative DFS:"<<endl;
    iterative_dfs(nodes, 0, adj_mat, visited);
    cout<<endl;

    //Calling recursive DFS
    cout<<"Recursive DFS"<<endl;
    recursive_dfs(0, adj_mat, visited);
    cout<<endl;

    //Calling iterative BFS
    cout<<"Iterative BFS:"<<endl;
    iterative_bfs(nodes, 0, adj_mat, visited);
    cout<<endl;

    //Calling recursive BFS
    queue<int> q;
    q.push(0);
    visited[0] = 1;
    cout<<"Recursive BFS:"<<endl;
    recursive_bfs(nodes, adj_mat, visited, q);
    cout<<endl;

    return 0;
}