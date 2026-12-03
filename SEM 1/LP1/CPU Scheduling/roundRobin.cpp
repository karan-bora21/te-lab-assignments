#include <iostream>
#include <queue>
using namespace std;
struct process {
    int pid;
    int at;
    int bt;
    int check;
};

void findWaitTime(process proc[], int n, int qtime, int wt[]){
    queue<int> q;
    q.push(proc[0].pid);
    int t = 0;
    int rt[n];
    int res;
    for(int i=0; i<n; i++){
        rt[i] = proc[i].bt;
    }
    while(!q.empty()){
       int x = q.front();
       cout<<x<<endl; 
       q.pop();
       for(int i=0; i<n; i++){
        if(proc[i].pid == x){
            rt[i] -= qtime;
            proc[i].check = 1;
            res = i;
        }
       }
       if(rt[res] <= 0) {
        t = t + (rt[res] + qtime);
        // cout<<t<<endl;
       }
       else{
        t = t + qtime;
        // cout<<t<<endl;
       }
       
       for(int i=0; i<n; i++){
        if((proc[i].at <= t) && (proc[i].check != 1)){
            // cout<<proc[i].pid<<endl;
            q.push(proc[i].pid);
            proc[i].check = 1;
        }
       }
       if(rt[res] > 0){
        q.push(proc[res].pid);
       }
       else{
        wt[res] = t - proc[res].at - proc[res].bt;
       }
    }
    for(int i=0; i<n; i++){
        cout<<wt[i]<<" ";
    }
    cout<<endl;
}
int main(){
    int wt[6];
    process proc[] = {{1, 0, 10, 0}, {2, 0, 2, 0}, {3, 0, 5, 0}, {4, 0, 6, 0}};
    findWaitTime(proc, 4, 3, wt);
    return 0;
}