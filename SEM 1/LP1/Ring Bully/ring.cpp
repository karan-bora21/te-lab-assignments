#include <iostream>
#include <vector>
using namespace std;

class ringElection{
    int total;
    vector <bool> state;
    vector <int> active_list;
    public:
    ringElection(int total_processes){
        total = total_processes;
        state = vector <bool> (total, true);
    }
    void up(int pos);
    void down(int pos);
    void election(int pos);
};

void ringElection :: up(int pos){
    state[pos-1] = true;
}

void ringElection :: down(int pos){
    state[pos-1] = false;
}

void ringElection :: election(int pos){
    if(pos > total){
        return;
    }
    if(state[pos-1] == false){
        cout<<"P"<<pos<<" cannot start the election"<<endl;
    }
    active_list.push_back(pos-1);
    int start = pos-1;
    int end = pos-2;
    while(start != end){
        cout<<"P"<<start+1<<" sends message to P"<<((start+1)%total)+1<<endl;
        if(state[(start+1)%total] == true){
            active_list.push_back((start+1)%total);
        }
        start = (start+1)%total;
    }
    for(int i=0; i<active_list.size(); i++){
        cout<<active_list[i]+1<<" ";
    }
    cout<<endl;
    int max = -1;
    for(int i=0; i<active_list.size(); i++){
        if(active_list[i] > max){
            max = active_list[i];
        }
    }
    cout<<"Election is won by P"<<max+1<<endl;
}
int main(){
    ringElection r(5);
    r.down(5);
    r.down(4);
    r.election(2);
    return 0;
}