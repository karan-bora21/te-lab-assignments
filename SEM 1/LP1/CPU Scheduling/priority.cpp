#include <iostream>
using namespace std;

struct process {
    int pid;
    int at;
    int bt;
    int priority;
};

void findWaitingTime(process proc[], int n, int wt[]){
    int pri[n] = {-1, -1, -1, -1, -1, -1, -1};
    int complete = 0;
    int t = 0;
    int shortest = 0;
    int min = 999;
    while(complete != n){
        min = 999;
        for(int i=0; i<n; i++){
            if(proc[i].at <= t && pri[i] != -2){
                pri[i] = proc[i].priority;
            }
        }
        for(int i=0; i<n; i++){
            if(pri[i]<min && pri[i]!=-1 && pri[i]!=-2){
                min = pri[i];
                shortest = i;
            }
        }
        cout<<shortest<<endl;
        t = t + proc[shortest].bt;
        wt[shortest] = t - proc[shortest].bt - proc[shortest].at;
        
        complete++;
        pri[shortest] = -2;
    }
    for(int i=0; i<n; i++){
        cout<<wt[i]<<" ";
    }
    cout<<endl;
}

void findTurnAroundTime(process proc[], int n, int wt[], int tat[]){
    for(int i=0; i<n; i++){
        tat[i] = proc[i].bt + wt[i];
    }
}

void findAvgTime(process proc[], int n){
    int wt[n], tat[n];
    findWaitingTime(proc, 7, wt);
    findTurnAroundTime(proc, 7, wt, tat);
    cout<<"ProcessID\tArrivalTime\tBurstTime\tPriority\tWaitTime\tTurnAroundTime"<<endl;
    for(int i=0; i<n; i++){
        cout<<proc[i].pid<<"\t\t"<<proc[i].at<<"\t\t"<<proc[i].bt<<"\t\t"<<proc[i].priority<<"\t\t"<<wt[i]<<"\t\t"<<tat[i]<<endl;
    }
}

int main(){
    
    process proc[] = {{1, 0, 3, 3}, {2, 2, 5, 6}, {3, 1, 4, 3}, {4, 4, 2, 5}, {5, 6, 9, 7}, {6, 5, 4, 4}, {7, 7, 10, 10}};
    findAvgTime(proc, 7);
    return 0;
}