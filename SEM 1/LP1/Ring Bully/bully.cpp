#include <iostream>
#include <vector>
using namespace std;

class bullyElection{
    int total;
    vector <bool> state;
    public:
    bullyElection(int total_process) {
        total = total_process;
        state = vector <bool> (total, true); 
    }
    void down(int pos);
    void up(int pos);
    void election(int pos);
};

void bullyElection :: down(int pos){
    state[pos-1] = false;
}


void bullyElection :: up(int pos){
    state[pos-1] = true;
}

void bullyElection :: election(int pos){
    if(pos > total){
        return; 
    }
    if(state[pos-1] == false){
        cout<<"P"<<pos<<" cannot start the election"<<endl;
        return;
    }
    for(int i=pos; i<total; i++){
        cout<<"P"<<pos<<" send election message to P"<<i+1<<endl;
    }
    int max = -1;
    for(int i=pos; i<total; i++){
        if(state[i]){
            cout<<"P"<<i+1<<" send OK message"<<endl;
        }
    }
    for(int i=pos; i<total; i++){
        if(state[i]){
            election(i+1);
            return;
        }
    }
    for(int i=0; i<total; i++){
        if(state[i]){
            if(i > max){
                max = i;
            }
        }
    }
    
    cout<<"P"<<max+1<<" is the new coordinator"<<endl;
    cout<<"P"<<max+1<<" sends message to all other processes"<<endl;
}
int main(){
    bullyElection b(5);
    b.down(2);
    b.election(1);
    return 0;
}